package main

import "flag"

type config struct {
	text   string
	mode   string
	key    string
	shift  int
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.text, "text", "", "")
	flag.StringVar(&c.mode, "mode", "caesar-brute", "")
	flag.StringVar(&c.key, "key", "", "")
	flag.IntVar(&c.shift, "shift", 0, "")
	flag.Parse()
	return c
}
