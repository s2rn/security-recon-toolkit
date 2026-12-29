package main

import "flag"

type config struct {
	url string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.url, "url", "", "")
	flag.Parse()
	return c
}
