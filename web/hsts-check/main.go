package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.target == "" {
		fmt.Fprintln(os.Stderr, "usage: hsts-check -url https://example.com")
		os.Exit(1)
	}

	r, status, err := checkHSTS(c.target)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	fmt.Printf("status: %d\n", status)
	if !r.present {
		fmt.Println("HSTS: NOT present -- site is vulnerable to SSL-stripping on first visit")
		return
	}

	fmt.Printf("HSTS: present, max-age=%d (%d days)\n", r.maxAge, r.maxAge/86400)
	fmt.Printf("includeSubDomains: %v\n", r.includeSub)
	fmt.Printf("preload: %v\n", r.preload)

	if r.maxAge < 15552000 {
		fmt.Println("note: max-age is below the commonly recommended 180-day (15552000s) minimum")
	}
}
