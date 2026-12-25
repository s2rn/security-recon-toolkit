package main

import (
	"flag"
	"fmt"
	"net"
	"os"
	"sort"
	"strconv"
	"strings"
	"sync"
	"time"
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

func main() {
	host := flag.String("host", "", "")
	ports := flag.String("ports", "1-1024", "")
	workers := flag.Int("workers", 200, "")
	timeout := flag.Duration("timeout", 800*time.Millisecond, "")
	flag.Parse()

	if *host == "" {
		fmt.Fprintln(os.Stderr, "usage: portscan -host <target> [-ports 1-1024] [-workers 200] [-timeout 800ms]")
		os.Exit(1)
	}

	targets := expandPorts(*ports)
	jobs := make(chan int)
	var mu sync.Mutex
	var open []int
	var wg sync.WaitGroup

	for i := 0; i < *workers; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			for p := range jobs {
				addr := net.JoinHostPort(*host, strconv.Itoa(p))
				conn, err := net.DialTimeout("tcp", addr, *timeout)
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
	for _, p := range open {
		fmt.Printf("%s:%d open\n", *host, p)
	}
}
