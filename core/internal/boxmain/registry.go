package boxmain

import (
	"RebCore/internal/balance"

	"github.com/sagernet/sing-box/adapter/outbound"
	"github.com/sagernet/sing-box/include"
)

// sing-box's outbounds plus our own.
func outboundRegistry() *outbound.Registry {
	registry := include.OutboundRegistry()
	balance.Register(registry)
	return registry
}
