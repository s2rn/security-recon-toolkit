package main

import (
	"crypto/tls"
	"fmt"
	"net"
)

func inspect(c config) error {
	addr := net.JoinHostPort(c.host, fmt.Sprintf("%d", c.port))
	conn, err := tls.Dial("tcp", addr, &tls.Config{InsecureSkipVerify: true})
	if err != nil {
		return err
	}
	defer conn.Close()

	state := conn.ConnectionState()
	fmt.Printf("version: %x\n", state.Version)
	fmt.Printf("cipher: %x\n", state.CipherSuite)
	for i, cert := range state.PeerCertificates {
		fmt.Printf("cert[%d] subject: %s\n", i, cert.Subject)
		fmt.Printf("cert[%d] issuer: %s\n", i, cert.Issuer)
		fmt.Printf("cert[%d] expires: %s\n", i, cert.NotAfter)
	}
	return nil
}
