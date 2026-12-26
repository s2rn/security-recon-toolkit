package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.root == "" {
		fmt.Fprintln(os.Stderr, "usage: fileintegrity -root <dir> [-baseline baseline.json] [-mode baseline|check]")
		os.Exit(1)
	}

	current, err := walkTree(c.root)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	if c.mode == "baseline" {
		if err := saveBaseline(c.baseline, current); err != nil {
			fmt.Fprintln(os.Stderr, err)
			os.Exit(1)
		}
		fmt.Printf("baseline written for %d files\n", len(current))
		return
	}

	old, err := loadBaseline(c.baseline)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	compare(old, current)
}
