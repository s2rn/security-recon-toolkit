package main

import (
	"fmt"
	"os"
	"sort"
)

func main() {
	c := parseFlags()
	if c.text == "" {
		fmt.Fprintln(os.Stderr, "usage: classiccipher -text <input> [-mode caesar|caesar-brute|rot13|rot47|atbash|vigenere] [-shift N] [-key word]")
		os.Exit(1)
	}

	switch c.mode {
	case "caesar":
		fmt.Println(caesarShift(c.text, c.shift))
	case "rot13":
		fmt.Println(rot13(c.text))
	case "rot47":
		fmt.Println(rot47(c.text))
	case "atbash":
		fmt.Println(atbash(c.text))
	case "vigenere":
		fmt.Println(vigenere(c.text, c.key, true))
	default:
		results := caesarBruteAll(c.text)
		sort.SliceStable(results, func(i, j int) bool {
			return englishLikeness(results[i]) > englishLikeness(results[j])
		})
		for i, r := range results {
			if i >= 5 {
				break
			}
			fmt.Println(r)
		}
	}
}
