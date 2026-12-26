package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.message == "" || c.key == "" {
		fmt.Fprintln(os.Stderr, "usage: hmaccheck -message <text> -key <secret> [-algo sha256] [-signature hex]")
		os.Exit(1)
	}

	computed := computeHMAC(c.message, c.key, c.algo)
	fmt.Printf("computed: %s\n", computed)

	if c.given != "" {
		if verify(c.message, c.key, c.algo, c.given) {
			fmt.Println("match: true")
		} else {
			fmt.Println("match: false")
		}
	}
}
