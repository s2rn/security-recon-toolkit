package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.target == "" {
		fmt.Fprintln(os.Stderr, "usage: wafdetect -url https://example.com")
		os.Exit(1)
	}
	found, err := detect(c.target)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	if len(found) == 0 {
		fmt.Println("no known WAF signature detected")
		return
	}
	for _, f := range found {
		fmt.Println(f)
	}
}
