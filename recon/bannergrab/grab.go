package main

import (
	"bufio"
	"toolkit/lib/netutil"
)

func grab(c config) (string, error) {
	conn, err := netutil.DialTCP(c.host, c.port, c.timeout)
	if err != nil {
		return "", err
	}
	defer conn.Close()
	conn.SetReadDeadline(deadline(c.timeout))
	line, _ := bufio.NewReader(conn).ReadString('\n')
	return line, nil
}
