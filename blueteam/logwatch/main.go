package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.logfile == "" {
		fmt.Fprintln(os.Stderr, "usage: logwatch -log <file> [-patterns path] [-context 0]")
		os.Exit(1)
	}

	patterns, err := loadPatterns(c.patterns)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	lines, err := readAllLines(c.logfile)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	hits := scanLines(lines, patterns)
	printHits(lines, hits, c.context)
	fmt.Fprintf(os.Stderr, "%d matches out of %d lines\n", len(hits), len(lines))
}
