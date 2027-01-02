package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.urlA == "" || c.urlB == "" {
		fmt.Fprintln(os.Stderr, "usage: httpheaders-diff -a https://host1 -b https://host2")
		os.Exit(1)
	}

	headersA, statusA, err := fetchHeaders(c.urlA)
	if err != nil {
		fmt.Fprintln(os.Stderr, "A:", err)
		os.Exit(1)
	}
	headersB, statusB, err := fetchHeaders(c.urlB)
	if err != nil {
		fmt.Fprintln(os.Stderr, "B:", err)
		os.Exit(1)
	}

	fmt.Printf("A status: %d, B status: %d\n", statusA, statusB)

	seen := make(map[string]bool)
	for _, k := range sortedKeys(headersA) {
		seen[k] = true
		if vb, ok := headersB[k]; !ok {
			fmt.Printf("only in A: %s: %s\n", k, headersA[k])
		} else if vb != headersA[k] {
			fmt.Printf("differs: %s: A=%q B=%q\n", k, headersA[k], vb)
		}
	}
	for _, k := range sortedKeys(headersB) {
		if !seen[k] {
			fmt.Printf("only in B: %s: %s\n", k, headersB[k])
		}
	}
}
