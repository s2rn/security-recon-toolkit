package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

func main() {
	c := parseFlags()
	if c.list == "" {
		fmt.Fprintln(os.Stderr, "usage: sslexpiry -list hosts.txt")
		os.Exit(1)
	}

	f, err := os.Open(c.list)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	defer f.Close()

	sc := bufio.NewScanner(f)
	for sc.Scan() {
		host := strings.TrimSpace(sc.Text())
		if host != "" {
			checkExpiry(host)
		}
	}
}
