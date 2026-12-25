package main

import (
	"fmt"
	"os"
	"strings"
)

func main() {
	c := parseFlags()
	if c.host == "" {
		fmt.Fprintln(os.Stderr, "usage: bannergrab -host <target> [-port 80] [-timeout 2s]")
		os.Exit(1)
	}
	line, err := grab(c)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Println(strings.TrimRight(line, "\r\n"))
}
