package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.list == "" {
		fmt.Fprintln(os.Stderr, "usage: httpprobe -list hosts.txt [-workers 50] [-timeout 3s]")
		os.Exit(1)
	}
	hosts, err := loadHosts(c.list)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	probe(hosts, c)
}
