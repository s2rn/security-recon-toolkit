package main

import (
	"fmt"
	"toolkit/lib/netutil"
	"toolkit/lib/pool"
)

func sweep(c config) error {
	hosts, err := netutil.ExpandCIDR(c.cidr)
	if err != nil {
		return err
	}
	pool.Run(c.workers, hosts, func(h string) {
		conn, err := netutil.DialTCP(h, c.port, c.timeout)
		if err == nil {
			conn.Close()
			fmt.Printf("%s up\n", h)
		}
	})
	return nil
}
