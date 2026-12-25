package main

import (
	"flag"
	"time"
)

type config struct {
	cidr    string
	port    int
	workers int
	timeout time.Duration
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.cidr, "cidr", "", "")
	flag.IntVar(&c.port, "port", 443, "")
	flag.IntVar(&c.workers, "workers", 256, "")
	flag.DurationVar(&c.timeout, "timeout", 500*time.Millisecond, "")
	flag.Parse()
	return c
}
