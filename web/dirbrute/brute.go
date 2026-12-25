package main

import (
	"fmt"
	"net/http"
	"strings"
	"time"
	"toolkit/lib/pool"
)

func brute(c config, words []string) {
	client := &http.Client{Timeout: c.timeout}
	pool.Run(c.workers, words, func(w string) {
		url := strings.TrimRight(c.base, "/") + "/" + w
		resp, err := client.Get(url)
		if err != nil {
			return
		}
		defer resp.Body.Close()
		if resp.StatusCode != 404 {
			fmt.Printf("%d %s\n", resp.StatusCode, url)
		}
		time.Sleep(10 * time.Millisecond)
	})
}
