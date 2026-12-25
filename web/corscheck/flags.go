package main

import "flag"

type config struct {
	target string
	origin string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.target, "url", "", "")
	flag.StringVar(&c.origin, "origin", "https://evil-test-origin.example", "")
	flag.Parse()
	return c
}
