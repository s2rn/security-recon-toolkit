package main

import (
	"bufio"
	"os"
	"strings"
)

type signature struct {
	name    string
	pattern string
}

func loadSignatures(path string) ([]signature, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()

	var sigs []signature
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		line := strings.TrimSpace(sc.Text())
		if line == "" || strings.HasPrefix(line, "#") {
			continue
		}
		parts := strings.SplitN(line, "|", 2)
		if len(parts) == 2 {
			sigs = append(sigs, signature{name: parts[0], pattern: parts[1]})
		}
	}
	return sigs, sc.Err()
}
