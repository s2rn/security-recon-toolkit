package main

import "strings"

func vigenere(text, key string, decrypt bool) string {
	if key == "" {
		return text
	}
	key = strings.ToLower(key)
	out := []rune(text)
	ki := 0
	for i, r := range out {
		var base rune
		switch {
		case r >= 'a' && r <= 'z':
			base = 'a'
		case r >= 'A' && r <= 'Z':
			base = 'A'
		default:
			continue
		}
		shift := rune(key[ki%len(key)]) - 'a'
		if decrypt {
			shift = -shift
		}
		out[i] = base + (r-base+shift+26)%26
		ki++
	}
	return string(out)
}
