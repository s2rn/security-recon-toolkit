package main

import (
	"net"
	"sort"
	"strconv"
	"strings"
	"sync"
)

func expandPorts(spec string) []int {
	var out []int
	for _, part := range strings.Split(spec, ",") {
		part = strings.TrimSpace(part)
		if part == "" {
			continue
		}
		if strings.Contains(part, "-") {
			bounds := strings.SplitN(part, "-", 2)
			lo, err1 := strconv.Atoi(bounds[0])
			hi, err2 := strconv.Atoi(bounds[1])
			if err1 != nil || err2 != nil || lo > hi {
				continue
			}
			for p := lo; p <= hi; p++ {
				out = append(out, p)
			}
			continue
		}
		p, err := strconv.Atoi(part)
		if err == nil {
			out = append(out, p)
		}
	}
	return out
}

func scan(c config) []int {
	targets := expandPorts(c.ports)
	jobs := make(chan int)
	var mu sync.Mutex
	var open []int
	var wg sync.WaitGroup

	for i := 0; i < c.workers; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			for p := range jobs {
				addr := net.JoinHostPort(c.host, strconv.Itoa(p))
				conn, err := net.DialTimeout("tcp", addr, c.timeout)
				if err == nil {
					conn.Close()
					mu.Lock()
					open = append(open, p)
					mu.Unlock()
				}
			}
		}()
	}

	for _, p := range targets {
		jobs <- p
	}
	close(jobs)
	wg.Wait()
	sort.Ints(open)
	return open
}
