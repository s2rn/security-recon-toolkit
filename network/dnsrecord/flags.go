package main

import "flag"

type config struct {
	domain string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.domain, "domain", "", "")
	flag.Parse()
	return c
}
