package main

import (
	"bufio"
	"encoding/json"
	"os"
	"strings"
	"time"
)

type finding struct {
	ID   int    `json:"id"`
	Text string `json:"text"`
}

type report struct {
	Target    string    `json:"target"`
	Generated time.Time `json:"generated"`
	Findings  []finding `json:"findings"`
}

func buildReport(c config) error {
	f, err := os.Open(c.findings)
	if err != nil {
		return err
	}
	defer f.Close()

	var items []finding
	sc := bufio.NewScanner(f)
	id := 1
	for sc.Scan() {
		line := strings.TrimSpace(sc.Text())
		if line != "" {
			items = append(items, finding{ID: id, Text: line})
			id++
		}
	}

	r := report{Target: c.target, Generated: time.Now().UTC(), Findings: items}
	w, err := os.Create(c.out)
	if err != nil {
		return err
	}
	defer w.Close()

	enc := json.NewEncoder(w)
	enc.SetIndent("", "  ")
	return enc.Encode(r)
}
