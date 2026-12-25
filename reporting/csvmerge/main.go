package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	files := os.Args[1:]
	var in []string
	for _, a := range files {
		if len(a) > 0 && a[0] != '-' {
			in = append(in, a)
		}
	}
	if len(in) == 0 {
		fmt.Fprintln(os.Stderr, "usage: csvmerge [-out merged.csv] file1 file2 ...")
		os.Exit(1)
	}
	if err := merge(in, c.out); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
