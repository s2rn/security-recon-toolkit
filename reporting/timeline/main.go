package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	var files []string
	for _, a := range os.Args[1:] {
		if len(a) > 0 && a[0] != '-' {
			files = append(files, a)
		}
	}
	if len(files) == 0 {
		fmt.Fprintln(os.Stderr, "usage: timeline [-out timeline.txt] file1 file2 ...")
		os.Exit(1)
	}
	if err := mergeSorted(files, c.out); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
