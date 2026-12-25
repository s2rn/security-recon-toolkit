package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.domain == "" {
		fmt.Fprintln(os.Stderr, "usage: subenum -domain <target> [-wordlist path] [-workers 100]")
		os.Exit(1)
	}
	words, err := loadWordlist(c.wordlist)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	resolveAll(c.domain, words, c.workers)
}
