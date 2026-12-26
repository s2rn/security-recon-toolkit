package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.text == "" {
		fmt.Fprintln(os.Stderr, "usage: entropycheck -value <string>")
		os.Exit(1)
	}
	v := analyze(c.text)
	fmt.Printf("length: %d\n", v.length)
	fmt.Printf("charset size: %d\n", v.charsetSize)
	fmt.Printf("estimated entropy: %.1f bits\n", v.bitsEntropy)
	fmt.Printf("verdict: %s\n", v.strength)
}
