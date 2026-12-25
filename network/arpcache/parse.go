package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

func parseARP(path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer f.Close()

	sc := bufio.NewScanner(f)
	first := true
	for sc.Scan() {
		if first {
			first = false
			continue
		}
		fields := strings.Fields(sc.Text())
		if len(fields) >= 6 {
			fmt.Printf("ip=%s mac=%s dev=%s\n", fields[0], fields[3], fields[5])
		}
	}
	return sc.Err()
}
