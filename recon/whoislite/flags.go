package main

import "flag"

type config struct {
	domain string
	server string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.domain, "domain", "", "")
	flag.StringVar(&c.server, "server", "whois.iana.org", "")
	flag.Parse()
	return c
}
