package main

import (
	"io"
	"net"
	"time"
)

func query(c config) (string, error) {
	conn, err := net.DialTimeout("tcp", c.server+":43", 5*time.Second)
	if err != nil {
		return "", err
	}
	defer conn.Close()
	conn.Write([]byte(c.domain + "\r\n"))
	data, err := io.ReadAll(conn)
	return string(data), err
}
