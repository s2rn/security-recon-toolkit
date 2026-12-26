package main

import "flag"

type config struct {
	target string
	max    int
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.target, "url", "", "")
	flag.IntVar(&c.max, "max", 10, "")
	flag.Parse()
	return c
}
