package main

import (
	"flag"
	"time"
)

type config struct {
	host    string
	port    int
	timeout time.Duration
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.host, "host", "", "")
	flag.IntVar(&c.port, "port", 80, "")
	flag.DurationVar(&c.timeout, "timeout", 2*time.Second, "")
	flag.Parse()
	return c
}
