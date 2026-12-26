package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	attempts, err := parseLog(c.logfile)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	detectBruteForce(attempts, c.threshold, c.window)
}
