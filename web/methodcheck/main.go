package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.target == "" {
		fmt.Fprintln(os.Stderr, "usage: methodcheck -url https://example.com")
		os.Exit(1)
	}
	allow, err := allowedMethods(c.target)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Printf("allow: %s\n", allow)
}
