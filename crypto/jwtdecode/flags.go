package main

import "flag"

type config struct {
	token string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.token, "token", "", "")
	flag.Parse()
	return c
}
