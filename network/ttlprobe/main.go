package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.host == "" {
		fmt.Fprintln(os.Stderr, "usage: ttlprobe -host <target> [-port 80] [-maxttl 30] [-timeout 500ms]")
		os.Exit(1)
	}
	for ttl := 1; ttl <= c.maxTTL; ttl++ {
		ok, err := probeOnce(c.host, c.port, ttl, c.timeout)
		if ok {
			fmt.Printf("ttl=%d result=reached\n", ttl)
			return
		}
		if err != nil {
			fmt.Printf("ttl=%d result=noreply\n", ttl)
		}
	}
}
