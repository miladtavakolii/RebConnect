package balance

import (
	"testing"
	"time"

	"github.com/sagernet/sing-box/adapter"
	"github.com/sagernet/sing-box/adapter/outbound"
)

type fake struct {
	adapter.Outbound
	tag string
}

func (f *fake) Network() []string { return []string{"tcp"} }
func (f *fake) Tag() string       { return f.tag }

func TestTurnsAndPassesOverBadMembers(t *testing.T) {
	a, b := &fake{tag: "a"}, &fake{tag: "b"}
	now := time.Unix(1000, 0)
	down := map[string]bool{}
	g := &Group{
		Adapter:    outbound.NewAdapter(Type, "g", nil, nil),
		interfaces: []string{"A", "B"},
		members:    []*member{{outbound: a}, {outbound: b}},
		linkUp:     func(name string) bool { return !down[name] },
		now:        func() time.Time { return now },
	}
	pick := func() string { return g.Selected("tcp").Tag() }
	expect := func(want ...string) {
		t.Helper()
		for _, w := range want {
			if got := pick(); got != w {
				t.Fatalf("picked %s, want %s", got, w)
			}
		}
	}
	expect("a", "b", "a", "b")

	down["A"] = true
	now = now.Add(linkRecheck)
	expect("b", "b")
	down["A"] = false
	now = now.Add(linkRecheck)

	for range failureLimit {
		g.DialFailed(b, "tcp", nil)
	}
	expect("a", "a")
	now = now.Add(benchTime + time.Second)
	expect("b", "a")

	if g.Selected("udp") != nil {
		t.Fatal("no member supports udp")
	}
}
