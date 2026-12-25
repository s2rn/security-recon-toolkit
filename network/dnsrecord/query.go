package main

import (
	"fmt"
	"net"
)

func queryAll(domain string) {
	if ips, err := net.LookupIP(domain); err == nil {
		for _, ip := range ips {
			fmt.Printf("A/AAAA %s\n", ip)
		}
	}
	if mx, err := net.LookupMX(domain); err == nil {
		for _, m := range mx {
			fmt.Printf("MX %s %d\n", m.Host, m.Pref)
		}
	}
	if txt, err := net.LookupTXT(domain); err == nil {
		for _, t := range txt {
			fmt.Printf("TXT %s\n", t)
		}
	}
	if ns, err := net.LookupNS(domain); err == nil {
		for _, n := range ns {
			fmt.Printf("NS %s\n", n.Host)
		}
	}
	if cname, err := net.LookupCNAME(domain); err == nil {
		fmt.Printf("CNAME %s\n", cname)
	}
}
