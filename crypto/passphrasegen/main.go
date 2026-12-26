package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	words, err := loadWords(c.wordlist)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	if len(words) == 0 {
		fmt.Fprintln(os.Stderr, "wordlist is empty")
		os.Exit(1)
	}
	for i := 0; i < c.count; i++ {
		fmt.Println(generate(words, c.words))
	}
}
