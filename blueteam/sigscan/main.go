package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.target == "" {
		fmt.Fprintln(os.Stderr, "usage: sigscan -path <file-or-dir> [-signatures path]")
		os.Exit(1)
	}

	sigs, err := loadSignatures(c.sigs)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	info, err := os.Stat(c.target)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	if info.IsDir() {
		scanTree(c.target, sigs)
	} else {
		scanFile(c.target, sigs)
	}
}
