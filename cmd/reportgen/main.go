package main

import (
	"bufio"
	"flag"
	"fmt"
	"os"
	"strings"
	"time"
)

func readLines(path string) ([]string, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()

	var lines []string
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		l := strings.TrimSpace(sc.Text())
		if l != "" {
			lines = append(lines, l)
		}
	}
	return lines, sc.Err()
}

func main() {
	title := flag.String("title", "Assessment Report", "")
	target := flag.String("target", "", "")
	findings := flag.String("findings", "", "")
	out := flag.String("out", "report.txt", "")
	flag.Parse()

	if *target == "" || *findings == "" {
		fmt.Fprintln(os.Stderr, "usage: reportgen -target <name> -findings <file> [-title text] [-out report.txt]")
		os.Exit(1)
	}

	lines, err := readLines(*findings)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	w, err := os.Create(*out)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	defer w.Close()

	fmt.Fprintf(w, "%s\n", *title)
	fmt.Fprintf(w, "Target: %s\n", *target)
	fmt.Fprintf(w, "Generated: %s\n", time.Now().UTC().Format(time.RFC3339))
	fmt.Fprintf(w, "%s\n\n", strings.Repeat("=", 40))
	for i, l := range lines {
		fmt.Fprintf(w, "[%02d] %s\n", i+1, l)
	}
}
