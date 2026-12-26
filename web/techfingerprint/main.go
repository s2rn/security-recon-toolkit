package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.target == "" {
		fmt.Fprintln(os.Stderr, "usage: techfingerprint -url https://example.com")
		os.Exit(1)
	}

	headers, body, err := fetch(c.target)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	if v := headers.Get("X-Powered-By"); v != "" {
		fmt.Printf("header X-Powered-By: %s\n", v)
	}
	if v := headers.Get("Server"); v != "" {
		fmt.Printf("header Server: %s\n", v)
	}
	for _, name := range matchBody(body) {
		fmt.Printf("body marker: %s\n", name)
	}
	for _, name := range matchCookies(headers.Values("Set-Cookie")) {
		fmt.Printf("cookie marker: %s\n", name)
	}
}
