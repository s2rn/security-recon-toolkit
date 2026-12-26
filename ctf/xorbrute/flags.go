package main

import "flag"

type config struct {
	input  string
	format string
	crib   string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.input, "data", "", "")
	flag.StringVar(&c.format, "format", "hex", "")
	flag.StringVar(&c.crib, "crib", "", "")
	flag.Parse()
	return c
}
