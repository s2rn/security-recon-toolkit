package main

func rot13(text string) string {
	return caesarShift(text, 13)
}

func rot47(text string) string {
	out := []rune(text)
	for i, r := range out {
		if r >= '!' && r <= '~' {
			out[i] = '!' + (r-'!'+47)%94
		}
	}
	return string(out)
}
