package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.prefix == "" {
		fmt.Fprintln(os.Stderr, "usage: macvendor -mac AA:BB:CC:DD:EE:FF [-db wordlists/oui-sample.csv]")
		os.Exit(1)
	}
	vendor, err := lookup(c.prefix, c.db)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Println(vendor)
}
