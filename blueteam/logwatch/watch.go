package main

import (
	"bufio"
	"fmt"
	"os"
)

func readAllLines(path string) ([]string, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()

	var lines []string
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		lines = append(lines, sc.Text())
	}
	return lines, sc.Err()
}

func printHits(lines []string, hits []hit, context int) {
	for _, h := range hits {
		fmt.Printf("line %d: %s\n", h.lineNo, h.line)
		if context > 0 {
			start := h.lineNo - 1 - context
			if start < 0 {
				start = 0
			}
			end := h.lineNo + context
			if end > len(lines) {
				end = len(lines)
			}
			for i := start; i < end; i++ {
				if i != h.lineNo-1 {
					fmt.Printf("  %d: %s\n", i+1, lines[i])
				}
			}
		}
	}
}
