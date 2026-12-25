package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.target == "" {
		fmt.Fprintln(os.Stderr, "usage: cookieaudit -url https://example.com")
		os.Exit(1)
	}
	if err := audit(c.target); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
