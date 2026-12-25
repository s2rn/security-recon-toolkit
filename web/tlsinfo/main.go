package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.host == "" {
		fmt.Fprintln(os.Stderr, "usage: tlsinfo -host example.com [-port 443]")
		os.Exit(1)
	}
	if err := inspect(c); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
