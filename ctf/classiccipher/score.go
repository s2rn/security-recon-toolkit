package main

func englishLikeness(text string) int {
	common := map[rune]bool{'e': true, 't': true, 'a': true, 'o': true, 'i': true, 'n': true, ' ': true}
	score := 0
	for _, r := range text {
		lower := r
		if lower >= 'A' && lower <= 'Z' {
			lower += 32
		}
		if common[lower] {
			score++
		}
	}
	return score
}
