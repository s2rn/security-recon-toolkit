package main

import "flag"

type config struct {
	ip string
	db string
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.ip, "ip", "", "")
	flag.StringVar(&c.db, "db", "wordlists/geoip-sample.csv", "")
	flag.Parse()
	return c
}
