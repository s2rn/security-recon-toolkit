package main

import "flag"

type config struct {
	host string
	port int
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.host, "host", "", "")
	flag.IntVar(&c.port, "port", 443, "")
	flag.Parse()
	return c
}
