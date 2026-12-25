package main

import (
	"bufio"
	"flag"
	"fmt"
	"net"
	"os"
	"strings"
	"sync"
)

func loadWordlist(path string) ([]string, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()

	var words []string
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		w := strings.TrimSpace(sc.Text())
		if w != "" && !strings.HasPrefix(w, "#") {
			words = append(words, w)
		}
	}
	return words, sc.Err()
}

func main() {
	domain := flag.String("domain", "", "")
	wordlist := flag.String("wordlist", "wordlists/subdomains-small.txt", "")
	workers := flag.Int("workers", 100, "")
	flag.Parse()

	if *domain == "" {
		fmt.Fprintln(os.Stderr, "usage: subenum -domain <target> [-wordlist path] [-workers 100]")
		os.Exit(1)
	}

	words, err := loadWordlist(*wordlist)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	jobs := make(chan string)
	var wg sync.WaitGroup
	var mu sync.Mutex

	for i := 0; i < *workers; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			for w := range jobs {
				host := w + "." + *domain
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
