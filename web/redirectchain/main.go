package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.target == "" {
		fmt.Fprintln(os.Stderr, "usage: redirectchain -url https://example.com [-max 10]")
		os.Exit(1)
	}
	hops, external := follow(c.target, c.max)
	for i, h := range hops {
		fmt.Printf("%d %d %s\n", i, h.status, h.url)
	}
	if external {
		fmt.Println("warning: chain leaves the original host at some point")
	}
}
