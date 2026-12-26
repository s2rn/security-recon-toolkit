package main

import "flag"

type config struct {
	root     string
	baseline string
	mode     string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.root, "root", "", "")
	flag.StringVar(&c.baseline, "baseline", "baseline.json", "")
	flag.StringVar(&c.mode, "mode", "check", "")
	flag.Parse()
	return c
}
