package main

import (
	"fmt"
	"time"
)

func detectBruteForce(attempts []attempt, threshold int, window time.Duration) {
	byIP := make(map[string][]attempt)
	for _, a := range attempts {
		if a.result == "fail" {
			byIP[a.ip] = append(byIP[a.ip], a)
		}
	}

	for ip, fails := range byIP {
		for i := 0; i < len(fails); i++ {
			count := 1
			for j := i + 1; j < len(fails); j++ {
				if fails[j].when.Sub(fails[i].when) <= window {
					count++
				}
			}
			if count >= threshold {
				fmt.Printf("%s: %d failed attempts within %s\n", ip, count, window)
				break
			}
		}
	}
}
