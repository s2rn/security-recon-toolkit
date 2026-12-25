package main

import (
	"flag"
	"fmt"
	"net/http"
	"os"
)

var expected = []string{
	"Content-Security-Policy",
	"Strict-Transport-Security",
	"X-Frame-Options",
	"X-Content-Type-Options",
	"Referrer-Policy",
	"Permissions-Policy",
}

func main() {
	target := flag.String("url", "", "")
	flag.Parse()

	if *target == "" {
		fmt.Fprintln(os.Stderr, "usage: headercheck -url https://example.com")
		os.Exit(1)
	}

	client := &http.Client{}
	resp, err := client.Get(*target)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	defer resp.Body.Close()

	fmt.Printf("%s -> %d\n", *target, resp.StatusCode)
	for _, h := range expected {
		if resp.Header.Get(h) == "" {
			fmt.Printf("missing: %s\n", h)
		} else {
			fmt.Printf("present: %s = %s\n", h, resp.Header.Get(h))
		}
	}
}
