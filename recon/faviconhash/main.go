package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.base == "" {
		fmt.Fprintln(os.Stderr, "usage: faviconhash -url https://example.com")
		os.Exit(1)
	}
	h, err := faviconHash(c.base)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Println(h)
}
