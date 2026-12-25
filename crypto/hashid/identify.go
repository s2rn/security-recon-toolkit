package main

import "regexp"

var patterns = []struct {
	name string
	re   *regexp.Regexp
}{
	{"MD5", regexp.MustCompile(`^[a-f0-9]{32}$`)},
	{"SHA1", regexp.MustCompile(`^[a-f0-9]{40}$`)},
	{"SHA256", regexp.MustCompile(`^[a-f0-9]{64}$`)},
	{"SHA512", regexp.MustCompile(`^[a-f0-9]{128}$`)},
	{"bcrypt", regexp.MustCompile(`^\$2[aby]\$`)},
	{"NTLM", regexp.MustCompile(`^[a-f0-9]{32}$`)},
}

func identify(value string) []string {
	var matches []string
	for _, p := range patterns {
		if p.re.MatchString(value) {
			matches = append(matches, p.name)
		}
	}
	return matches
}
