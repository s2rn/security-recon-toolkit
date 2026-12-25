package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	sum, err := hashFile(c.input, c.algo)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Println(sum)
}
