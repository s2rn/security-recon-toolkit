package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.ip == "" {
		fmt.Fprintln(os.Stderr, "usage: geoiplite -ip <address> [-db wordlists/geoip-sample.csv]")
		os.Exit(1)
	}
	country, err := lookup(c.ip, c.db)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Println(country)
}
