package main

import (
	"crypto/tls"
	"fmt"
	"net"
)

var candidateCiphers = []struct {
	id   uint16
	name string
}{
	{tls.TLS_RSA_WITH_RC4_128_SHA, "TLS_RSA_WITH_RC4_128_SHA (weak)"},
	{tls.TLS_RSA_WITH_3DES_EDE_CBC_SHA, "TLS_RSA_WITH_3DES_EDE_CBC_SHA (weak)"},
	{tls.TLS_RSA_WITH_AES_128_CBC_SHA, "TLS_RSA_WITH_AES_128_CBC_SHA"},
	{tls.TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256, "TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256"},
	{tls.TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384, "TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384"},
	{tls.TLS_ECDHE_RSA_WITH_CHACHA20_POLY1305, "TLS_ECDHE_RSA_WITH_CHACHA20_POLY1305"},
	{tls.TLS_AES_128_GCM_SHA256, "TLS_AES_128_GCM_SHA256 (TLS 1.3)"},
	{tls.TLS_AES_256_GCM_SHA384, "TLS_AES_256_GCM_SHA384 (TLS 1.3)"},
	{tls.TLS_CHACHA20_POLY1305_SHA256, "TLS_CHACHA20_POLY1305_SHA256 (TLS 1.3)"},
}

func probeCipher(addr, host string, cipherID uint16) bool {
	conf := &tls.Config{
		InsecureSkipVerify: true,
		ServerName:         host,
		CipherSuites:       []uint16{cipherID},
		MaxVersion:         tls.VersionTLS12,
	}
	conn, err := tls.Dial("tcp", addr, conf)
	if err != nil {
		return false
	}
	conn.Close()
	return true
}

func probeAll(host string, port int) []string {
	addr := net.JoinHostPort(host, fmt.Sprintf("%d", port))
	var accepted []string
	for _, c := range candidateCiphers {
		if probeCipher(addr, host, c.id) {
			accepted = append(accepted, c.name)
		}
	}
	return accepted
}
