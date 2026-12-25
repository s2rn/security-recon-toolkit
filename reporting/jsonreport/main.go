package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.target == "" || c.findings == "" {
		fmt.Fprintln(os.Stderr, "usage: jsonreport -target <name> -findings <file> [-out report.json]")
		os.Exit(1)
	}
	if err := buildReport(c); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
