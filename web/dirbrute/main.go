package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.base == "" {
		fmt.Fprintln(os.Stderr, "usage: dirbrute -url https://example.com [-wordlist path] [-workers 40] [-timeout 3s]")
		os.Exit(1)
	}
	words, err := loadWordlist(c.wordlist)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	brute(c, words)
}
