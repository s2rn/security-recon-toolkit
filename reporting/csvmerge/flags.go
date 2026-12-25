package main

import "flag"

type config struct {
	out string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.out, "out", "merged.csv", "")
	flag.Parse()
	return c
}
