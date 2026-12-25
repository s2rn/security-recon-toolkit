package main

import "flag"

type config struct {
	prefix string
	db     string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.prefix, "mac", "", "")
	flag.StringVar(&c.db, "db", "wordlists/oui-sample.csv", "")
	flag.Parse()
	return c
}
