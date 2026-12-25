package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.host == "" {
		fmt.Fprintln(os.Stderr, "usage: portscan -host <target> [-ports 1-1024] [-workers 200] [-timeout 800ms]")
		os.Exit(1)
	}
	report(c.host, scan(c))
}
