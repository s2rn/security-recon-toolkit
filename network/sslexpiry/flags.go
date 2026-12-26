package main

import "flag"

type config struct {
	list string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.list, "list", "", "")
	flag.Parse()
	return c
}
