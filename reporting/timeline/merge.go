package main

import (
	"bufio"
	"os"
	"sort"
	"strings"
)

func mergeSorted(files []string, out string) error {
	var lines []string
	for _, path := range files {
		f, err := os.Open(path)
		if err != nil {
			continue
		}
		sc := bufio.NewScanner(f)
		for sc.Scan() {
			l := strings.TrimSpace(sc.Text())
			if l != "" {
				lines = append(lines, l)
			}
		}
		f.Close()
	}
	sort.Strings(lines)

	w, err := os.Create(out)
	if err != nil {
		return err
	}
	defer w.Close()
	for _, l := range lines {
		w.WriteString(l + "\n")
	}
	return nil
}
