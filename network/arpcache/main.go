package main

import (
	"fmt"
	"os"
)

func main() {
	if err := parseARP("/proc/net/arp"); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
