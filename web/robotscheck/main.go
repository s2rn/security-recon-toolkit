package main

import (
	"fmt"
	"os"
	"strings"
)

func main() {
	c := parseFlags()
	if c.base == "" {
		fmt.Fprintln(os.Stderr, "usage: robotscheck -url https://example.com")
		os.Exit(1)
	}
	base := strings.TrimRight(c.base, "/")
	body, status, err := fetchText(base + "/robots.txt")
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Printf("robots.txt -> %d\n", status)
	for _, line := range disallowedLines(body) {
		fmt.Println(line)
	}
	_, smStatus, _ := fetchText(base + "/sitemap.xml")
	fmt.Printf("sitemap.xml -> %d\n", smStatus)
}
