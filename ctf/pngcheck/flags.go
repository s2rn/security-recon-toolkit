package main

import "flag"

type config struct {
	path string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.path, "file", "", "")
	flag.Parse()
	return c
}
