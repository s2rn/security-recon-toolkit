package main

import (
	"crypto/tls"
	"fmt"
	"net"
	"time"
)

func checkExpiry(hostPort string) {
	host, _, err := net.SplitHostPort(hostPort)
	if err != nil {
		host = hostPort
		hostPort = hostPort + ":443"
	}
	conn, err := tls.DialWithDialer(&net.Dialer{Timeout: 5 * time.Second}, "tcp", hostPort, &tls.Config{ServerName: host, InsecureSkipVerify: true})
	if err != nil {
		fmt.Printf("%s error: %v\n", hostPort, err)
		return
	}
	defer conn.Close()

	certs := conn.ConnectionState().PeerCertificates
	if len(certs) == 0 {
		fmt.Printf("%s no certificate\n", hostPort)
		return
	}
	expiry := certs[0].NotAfter
	days := int(time.Until(expiry).Hours() / 24)
	fmt.Printf("%s expires %s (%d days left)\n", hostPort, expiry.Format("2006-01-02"), days)
}
