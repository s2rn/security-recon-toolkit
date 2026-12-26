package main

func caesarShift(text string, shift int) string {
	out := []rune(text)
	for i, r := range out {
		switch {
		case r >= 'a' && r <= 'z':
			out[i] = 'a' + (r-'a'+rune(shift)+26)%26
		case r >= 'A' && r <= 'Z':
			out[i] = 'A' + (r-'A'+rune(shift)+26)%26
		}
	}
	return string(out)
}

func caesarBruteAll(text string) []string {
	var out []string
	for s := 0; s < 26; s++ {
		out = append(out, caesarShift(text, s))
	}
	return out
}
