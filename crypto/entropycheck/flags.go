package main

import "flag"

type config struct {
	text string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.text, "value", "", "")
	flag.Parse()
	return c
}
