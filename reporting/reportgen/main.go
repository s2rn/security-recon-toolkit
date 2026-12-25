package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.target == "" || c.findings == "" {
		fmt.Fprintln(os.Stderr, "usage: reportgen -target <name> -findings <file> [-title text] [-out report.txt]")
		os.Exit(1)
	}
	lines, err := readLines(c.findings)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	if err := build(c, lines); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
