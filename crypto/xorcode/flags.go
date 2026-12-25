package main

import "flag"

type config struct {
	key string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.key, "key", "", "")
	flag.Parse()
	return c
}
