package main

import "fmt"

func report(host string, ports []int) {
	for _, p := range ports {
		fmt.Printf("%s:%d open\n", host, p)
	}
}
