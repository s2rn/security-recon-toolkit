package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.host == "" {
		fmt.Fprintln(os.Stderr, "usage: tlsciphers -host <target> [-port 443]")
		os.Exit(1)
	}
	accepted := probeAll(c.host, c.port)
	if len(accepted) == 0 {
		fmt.Println("no candidate TLS 1.2 cipher suites were accepted (server may require TLS 1.3 only)")
		return
	}
	for _, name := range accepted {
		fmt.Println(name)
	}
}
