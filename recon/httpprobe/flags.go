package main

import (
	"flag"
	"time"
)

type config struct {
	list    string
	workers int
	timeout time.Duration
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.list, "list", "", "")
	flag.IntVar(&c.workers, "workers", 50, "")
	flag.DurationVar(&c.timeout, "timeout", 3*time.Second, "")
	flag.Parse()
	return c
}
