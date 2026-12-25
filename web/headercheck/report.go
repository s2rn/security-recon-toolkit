package main

import (
	"fmt"
	"net/http"
)

func report(target string, resp *http.Response) {
	fmt.Printf("%s -> %d\n", target, resp.StatusCode)
	for _, h := range expected {
		if resp.Header.Get(h) == "" {
			fmt.Printf("missing: %s\n", h)
		} else {
			fmt.Printf("present: %s = %s\n", h, resp.Header.Get(h))
		}
	}
}
