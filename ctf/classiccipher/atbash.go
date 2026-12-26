package main

func atbash(text string) string {
	out := []rune(text)
	for i, r := range out {
		switch {
		case r >= 'a' && r <= 'z':
			out[i] = 'z' - (r - 'a')
		case r >= 'A' && r <= 'Z':
			out[i] = 'Z' - (r - 'A')
		}
	}
	return string(out)
}
