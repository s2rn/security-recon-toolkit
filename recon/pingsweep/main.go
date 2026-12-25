package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.cidr == "" {
		fmt.Fprintln(os.Stderr, "usage: pingsweep -cidr 192.168.1.0/24 [-port 443] [-workers 256] [-timeout 500ms]")
		os.Exit(1)
	}
	if err := sweep(c); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
