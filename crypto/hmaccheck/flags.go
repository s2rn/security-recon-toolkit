package main

import "flag"

type config struct {
	message string
	key     string
	given   string
	algo    string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.message, "message", "", "")
	flag.StringVar(&c.key, "key", "", "")
	flag.StringVar(&c.given, "signature", "", "")
	flag.StringVar(&c.algo, "algo", "sha256", "")
	flag.Parse()
	return c
}
