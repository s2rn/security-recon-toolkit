package main

import (
	"fmt"
	"net"
	"syscall"
	"time"
)

func probeOnce(host string, port int, ttl int, timeout time.Duration) (bool, error) {
	d := net.Dialer{
		Timeout: timeout,
		Control: func(network, address string, c syscall.RawConn) error {
			var sockErr error
			err := c.Control(func(fd uintptr) {
				sockErr = syscall.SetsockoptInt(int(fd), syscall.IPPROTO_IP, syscall.IP_TTL, ttl)
			})
			if err != nil {
				return err
			}
			return sockErr
		},
	}
	addr := fmt.Sprintf("%s:%d", host, port)
	conn, err := d.Dial("tcp", addr)
	if err != nil {
		return false, err
	}
	conn.Close()
	return true, nil
}
