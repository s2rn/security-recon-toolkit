package main

import "flag"

type config struct {
	target string
	sigs   string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.target, "path", "", "")
	flag.StringVar(&c.sigs, "signatures", "blueteam/sigscan/signatures.txt", "")
	flag.Parse()
	return c
}
