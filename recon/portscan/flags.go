package main

import (
	"flag"
	"time"
)

type config struct {
	host    string
	ports   string
	workers int
	timeout time.Duration
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.host, "host", "", "")
	flag.StringVar(&c.ports, "ports", "1-1024", "")
	flag.IntVar(&c.workers, "workers", 200, "")
	flag.DurationVar(&c.timeout, "timeout", 800*time.Millisecond, "")
	flag.Parse()
	return c
}
