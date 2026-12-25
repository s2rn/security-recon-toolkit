package main

import "flag"

type config struct {
	target   string
	findings string
	out      string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.target, "target", "", "")
	flag.StringVar(&c.findings, "findings", "", "")
	flag.StringVar(&c.out, "out", "report.json", "")
	flag.Parse()
	return c
}
