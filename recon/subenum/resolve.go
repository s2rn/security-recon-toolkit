package main

import (
	"fmt"
	"net"
	"strings"
	"sync"
)

func resolveAll(domain string, words []string, workers int) {
	jobs := make(chan string)
	var wg sync.WaitGroup
	var mu sync.Mutex

	for i := 0; i < workers; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			for w := range jobs {
				host := w + "." + domain
				ips, err := net.LookupHost(host)
				if err == nil && len(ips) > 0 {
					mu.Lock()
					fmt.Printf("%s %s\n", host, strings.Join(ips, ","))
					mu.Unlock()
				}
			}
		}()
	}

	for _, w := range words {
		jobs <- w
	}
	close(jobs)
	wg.Wait()
}
