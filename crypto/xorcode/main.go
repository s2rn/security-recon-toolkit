package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.key == "" {
		fmt.Fprintln(os.Stderr, "usage: xorcode -key <text> < input > output")
		os.Exit(1)
	}
	if err := xorStream(os.Stdin, os.Stdout, []byte(c.key)); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
