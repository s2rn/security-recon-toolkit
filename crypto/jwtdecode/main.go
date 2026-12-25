package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.token == "" {
		fmt.Fprintln(os.Stderr, "usage: jwtdecode -token <jwt>")
		os.Exit(1)
	}
	header, payload, err := decodeJWT(c.token)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Println(header)
	fmt.Println(payload)
}
