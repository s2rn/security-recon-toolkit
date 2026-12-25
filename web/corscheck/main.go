package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.target == "" {
		fmt.Fprintln(os.Stderr, "usage: corscheck -url https://example.com [-origin https://test.example]")
		os.Exit(1)
	}
	allow, reflects, err := check(c)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Printf("access-control-allow-origin: %s\n", allow)
	fmt.Printf("reflects-arbitrary-origin: %v\n", reflects)
}
