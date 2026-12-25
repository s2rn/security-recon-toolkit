package main

import (
	"bufio"
	"os"
	"strings"
)

func normalizePrefix(mac string) string {
	mac = strings.ToUpper(mac)
	fields := strings.Split(mac, ":")
	if len(fields) < 3 {
		return mac
	}
	return strings.Join(fields[:3], ":")
}

func lookup(prefix, dbPath string) (string, error) {
	f, err := os.Open(dbPath)
	if err != nil {
		return "", err
	}
	defer f.Close()

	target := normalizePrefix(prefix)
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		fields := strings.SplitN(sc.Text(), ",", 2)
		if len(fields) == 2 && strings.EqualFold(fields[0], target) {
			return fields[1], sc.Err()
		}
	}
	return "unknown", sc.Err()
}
