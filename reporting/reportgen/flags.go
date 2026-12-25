package main

import "flag"

type config struct {
	title    string
	target   string
	findings string
	out      string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.title, "title", "Assessment Report", "")
	flag.StringVar(&c.target, "target", "", "")
	flag.StringVar(&c.findings, "findings", "", "")
	flag.StringVar(&c.out, "out", "report.txt", "")
	flag.Parse()
	return c
}
