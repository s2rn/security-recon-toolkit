package main

import (
	"flag"
	"time"
)

type config struct {
	base     string
	wordlist string
	workers  int
	timeout  time.Duration
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.base, "url", "", "")
	flag.StringVar(&c.wordlist, "wordlist", "wordlists/common-webdirs.txt", "")
	flag.IntVar(&c.workers, "workers", 40, "")
	flag.DurationVar(&c.timeout, "timeout", 3*time.Second, "")
	flag.Parse()
	return c
}
