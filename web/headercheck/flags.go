package main

import "flag"

type config struct {
	target string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.target, "url", "", "")
	flag.Parse()
	return c
}
