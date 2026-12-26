package main

import (
	"bufio"
	"os"
	"strings"
	"time"
)

type attempt struct {
	when   time.Time
	ip     string
	user   string
	result string
}

func parseLog(path string) ([]attempt, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()

	var out []attempt
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		fields := strings.Split(sc.Text(), "|")
		if len(fields) != 4 {
			continue
		}
		t, err := time.Parse(time.RFC3339, fields[0])
		if err != nil {
			continue
		}
		out = append(out, attempt{when: t, ip: fields[1], user: fields[2], result: fields[3]})
	}
	return out, sc.Err()
}
