package main

import (
	"bufio"
	"encoding/binary"
	"net"
	"os"
	"strings"
)

func ipToInt(ip net.IP) uint32 {
	ip4 := ip.To4()
	if ip4 == nil {
		return 0
	}
	return binary.BigEndian.Uint32(ip4)
}

func lookup(ipStr, dbPath string) (string, error) {
	ip := net.ParseIP(ipStr)
	if ip == nil {
		return "", os.ErrInvalid
	}
	target := ipToInt(ip)

	f, err := os.Open(dbPath)
	if err != nil {
		return "", err
	}
	defer f.Close()

	sc := bufio.NewScanner(f)
	for sc.Scan() {
		fields := strings.Split(sc.Text(), ",")
		if len(fields) != 3 {
			continue
		}
		lo := ipToInt(net.ParseIP(fields[0]))
		hi := ipToInt(net.ParseIP(fields[1]))
		if target >= lo && target <= hi {
			return fields[2], nil
		}
	}
	return "unknown", sc.Err()
}
