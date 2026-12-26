package main

import (
	"bufio"
	"crypto/rand"
	"math/big"
	"os"
	"strings"
)

func loadWords(path string) ([]string, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()

	var words []string
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		w := strings.TrimSpace(sc.Text())
		if w != "" {
			words = append(words, w)
		}
	}
	return words, sc.Err()
}

func randomIndex(n int) int {
	max := big.NewInt(int64(n))
	v, _ := rand.Int(rand.Reader, max)
	return int(v.Int64())
}

func generate(words []string, wordsPerPhrase int) string {
	var parts []string
	for i := 0; i < wordsPerPhrase; i++ {
		w := words[randomIndex(len(words))]
		parts = append(parts, capitalize(w))
	}
	digit := randomIndex(90) + 10
	return strings.Join(parts, "-") + "-" + big.NewInt(int64(digit)).String()
}

func capitalize(s string) string {
	s = strings.ToLower(s)
	if len(s) == 0 {
		return s
	}
	return strings.ToUpper(s[:1]) + s[1:]
}
