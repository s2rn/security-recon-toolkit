package main

import "flag"

type config struct {
	decode bool
}

func parseFlags() config {
	var c config
	flag.BoolVar(&c.decode, "d", false, "")
	flag.Parse()
	return c
}
