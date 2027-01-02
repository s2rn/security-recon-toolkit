package main

import "flag"

type config struct {
	urlA string
	urlB string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.urlA, "a", "", "")
	flag.StringVar(&c.urlB, "b", "", "")
	flag.Parse()
	return c
}
