package main

import (
	"fmt"
	"os"
)

func main() {
	if len(os.Args) < 2 {
		fmt.Fprintln(os.Stderr, "usage: hashid <value>")
		os.Exit(1)
	}
	for _, m := range identify(os.Args[1]) {
		fmt.Println(m)
	}
}
