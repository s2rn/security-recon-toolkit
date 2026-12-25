package main

import "flag"

type config struct {
	base string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.base, "url", "", "")
	flag.Parse()
	return c
}
