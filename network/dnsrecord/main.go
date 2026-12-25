package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.domain == "" {
		fmt.Fprintln(os.Stderr, "usage: dnsrecord -domain example.com")
		os.Exit(1)
	}
	queryAll(c.domain)
}
