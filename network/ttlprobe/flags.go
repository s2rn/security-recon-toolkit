package main

import (
	"flag"
	"time"
)

type config struct {
	host    string
	port    int
	maxTTL  int
	timeout time.Duration
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.host, "host", "", "")
	flag.IntVar(&c.port, "port", 80, "")
	flag.IntVar(&c.maxTTL, "maxttl", 30, "")
	flag.DurationVar(&c.timeout, "timeout", 500*time.Millisecond, "")
	flag.Parse()
	return c
}
