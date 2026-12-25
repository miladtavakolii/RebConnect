// Package balance is the "balance" outbound group: each new connection takes the next member in turn, so
// several network adapters carry traffic at once. One connection stays on one adapter for its whole life.
package balance

import (
	"context"
	"io"
	"net"
	"sync"
	"time"

	"github.com/sagernet/sing-box/adapter"
	"github.com/sagernet/sing-box/adapter/outbound"
	"github.com/sagernet/sing-box/log"
	E "github.com/sagernet/sing/common/exceptions"
	M "github.com/sagernet/sing/common/metadata"
	N "github.com/sagernet/sing/common/network"
	"github.com/sagernet/sing/service"
)

const (
	Type = "balance"

	linkRecheck   = 2 * time.Second
	failureWindow = 10 * time.Second
	failureLimit  = 3
	benchTime     = 30 * time.Second
)

type Options struct {
	Outbounds []string `json:"outbounds" reference:"outbound"`
	// Interfaces names the adapter behind each member, in the same order, so a disconnected one is passed over.
	Interfaces []string `json:"interfaces,omitempty"`
}

func Register(registry *outbound.Registry) {
	outbound.Register[Options](registry, Type, New)
}

var (
	_ adapter.OutboundGroup       = (*Group)(nil)
	_ adapter.DialFailureListener = (*Group)(nil)
)

type member struct {
	outbound     adapter.Outbound
	failures     int
	firstFailure time.Time
	benchedUntil time.Time
}

type Group struct {
	outbound.Adapter
	manager    adapter.OutboundManager
	tags       []string
	interfaces []string

	access    sync.Mutex
	members   []*member
	next      int
	up        []bool
	checkedAt time.Time
	// linkUp and now are swapped out by tests.
	linkUp func(string) bool
	now    func() time.Time
}

func New(ctx context.Context, _ adapter.Router, _ log.ContextLogger, tag string, options Options) (adapter.Outbound, error) {
	if len(options.Outbounds) == 0 {
		return nil, E.New("missing tags")
	}
	if len(options.Interfaces) != 0 && len(options.Interfaces) != len(options.Outbounds) {
		return nil, E.New("interfaces must match outbounds")
	}
	return &Group{
		Adapter:    outbound.NewAdapter(Type, tag, nil, options.Outbounds),
		manager:    service.FromContext[adapter.OutboundManager](ctx),
		tags:       options.Outbounds,
		interfaces: options.Interfaces,
		linkUp:     interfaceUp,
		now:        time.Now,
	}, nil
}

func (g *Group) Start(stage adapter.StartStage, _ *adapter.Scope) error {
	if stage != adapter.StartStateStart {
		return nil
	}
	members := make([]*member, 0, len(g.tags))
	for i, tag := range g.tags {
		detour, loaded := g.manager.Outbound(tag)
		if !loaded {
			return E.New("outbound ", i, " not found: ", tag)
		}
		members = append(members, &member{outbound: detour})
	}
	g.access.Lock()
	g.members = members
	g.access.Unlock()
	return nil
}

func interfaceUp(name string) bool {
	iface, err := net.InterfaceByName(name)
	if err != nil || iface.Flags&net.FlagUp == 0 || iface.Flags&net.FlagRunning == 0 {
		return false
	}
	addresses, err := iface.Addrs()
	if err != nil {
		return false
	}
	for _, address := range addresses {
		if prefix, ok := address.(*net.IPNet); ok && prefix.IP.IsGlobalUnicast() {
			return true
		}
	}
	return false
}

// links reports which members have a working adapter; the answer is reused for a moment. Callers hold g.access.
func (g *Group) links(now time.Time) []bool {
	if g.up != nil && now.Sub(g.checkedAt) < linkRecheck {
		return g.up
	}
	g.up = make([]bool, len(g.members))
	for i := range g.members {
		g.up[i] = len(g.interfaces) == 0 || g.linkUp(g.interfaces[i])
	}
	g.checkedAt = now
	return g.up
}

func (g *Group) Selected(network string) adapter.Outbound {
	g.access.Lock()
	defer g.access.Unlock()
	now := g.now()
	up := g.links(now)
	// Healthy members first; with none left, any member beats refusing the connection.
	for _, strict := range []bool{true, false} {
		for offset := range g.members {
			index := (g.next + offset) % len(g.members)
			candidate := g.members[index]
			if strict && (!up[index] || now.Before(candidate.benchedUntil)) {
				continue
			}
			if !supports(candidate.outbound, network) {
				continue
			}
			g.next = index + 1
			return candidate.outbound
		}
	}
	return nil
}

func supports(it adapter.Outbound, network string) bool {
	for _, supported := range it.Network() {
		if supported == network {
			return true
		}
	}
	return false
}

// DialFailed benches a member for a while after several failures close together, such as a link with no internet.
func (g *Group) DialFailed(failed adapter.Outbound, _ string, _ error) {
	g.access.Lock()
	defer g.access.Unlock()
	now := g.now()
	for _, candidate := range g.members {
		if candidate.outbound != failed {
			continue
		}
		if now.Sub(candidate.firstFailure) > failureWindow {
			candidate.firstFailure, candidate.failures = now, 0
		}
		candidate.failures++
		if candidate.failures >= failureLimit {
			candidate.benchedUntil, candidate.failures = now.Add(benchTime), 0
		}
	}
}

func (g *Group) Network() []string { return []string{N.NetworkTCP, N.NetworkUDP} }

func (g *Group) All() []string { return g.tags }

func (g *Group) References() ([]string, []string) { return g.tags, nil }

func (g *Group) AttachConnection(io.Closer) func() { return func() {} }

func (g *Group) DialContext(ctx context.Context, network string, destination M.Socksaddr) (net.Conn, error) {
	selected := g.Selected(N.NetworkName(network))
	if selected == nil {
		return nil, E.New("no member supports ", network)
	}
	return selected.DialContext(ctx, network, destination)
}

func (g *Group) ListenPacket(ctx context.Context, destination M.Socksaddr) (net.PacketConn, error) {
	selected := g.Selected(N.NetworkUDP)
	if selected == nil {
		return nil, E.New("no member supports udp")
	}
	return selected.ListenPacket(ctx, destination)
}
