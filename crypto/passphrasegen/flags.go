package main

import "flag"

type config struct {
	wordlist string
	words    int
	count    int
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.wordlist, "wordlist", "wordlists/common-usernames.txt", "")
	flag.IntVar(&c.words, "words", 4, "")
	flag.IntVar(&c.count, "count", 5, "")
	flag.Parse()
	return c
}
