package main

import "fmt"

func compare(old, current map[string]string) {
	for path, oldSum := range old {
		newSum, ok := current[path]
		if !ok {
			fmt.Printf("removed %s\n", path)
			continue
		}
		if newSum != oldSum {
			fmt.Printf("modified %s\n", path)
		}
	}
	for path := range current {
		if _, ok := old[path]; !ok {
			fmt.Printf("added %s\n", path)
		}
	}
}
