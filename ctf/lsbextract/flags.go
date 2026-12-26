package main

import "flag"

type config struct {
	path    string
	bits    int
	channel string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.path, "file", "", "")
	flag.IntVar(&c.bits, "bits", 1, "")
	flag.StringVar(&c.channel, "channel", "all", "")
	flag.Parse()
	return c
}
