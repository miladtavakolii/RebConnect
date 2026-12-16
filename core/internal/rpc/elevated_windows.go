package rpc

import "RebCore/internal/elevation"

func isElevated() bool {
	return elevation.Elevated()
}
