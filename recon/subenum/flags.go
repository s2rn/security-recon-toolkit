package main

import "flag"

type config struct {
	domain   string
	wordlist string
	workers  int
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.domain, "domain", "", "")
	flag.StringVar(&c.wordlist, "wordlist", "wordlists/subdomains-small.txt", "")
	flag.IntVar(&c.workers, "workers", 100, "")
	flag.Parse()
	return c
}
