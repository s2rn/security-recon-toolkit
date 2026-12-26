package main

import "regexp"

type hit struct {
	lineNo  int
	line    string
	pattern string
}

func scanLines(lines []string, patterns []*regexp.Regexp) []hit {
	var hits []hit
	for i, line := range lines {
		for _, re := range patterns {
			if re.MatchString(line) {
				hits = append(hits, hit{lineNo: i + 1, line: line, pattern: re.String()})
				break
			}
		}
	}
	return hits
}
