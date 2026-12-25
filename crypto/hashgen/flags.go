package main

import "flag"

type config struct {
	input string
	algo  string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.input, "file", "", "")
	flag.StringVar(&c.algo, "algo", "sha256", "")
	flag.Parse()
	return c
}
