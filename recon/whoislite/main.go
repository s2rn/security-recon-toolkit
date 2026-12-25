package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.domain == "" {
		fmt.Fprintln(os.Stderr, "usage: whoislite -domain example.com [-server whois.iana.org]")
		os.Exit(1)
	}
	out, err := query(c)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Print(out)
}
