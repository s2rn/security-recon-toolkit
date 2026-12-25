package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
	"toolkit/lib/httpclient"
	"toolkit/lib/pool"
)

func loadHosts(path string) ([]string, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()
	var hosts []string
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		h := strings.TrimSpace(sc.Text())
		if h != "" {
			hosts = append(hosts, h)
		}
	}
	return hosts, sc.Err()
}

func probe(hosts []string, c config) {
	client := httpclient.New(c.timeout)
	pool.Run(c.workers, hosts, func(h string) {
		for _, scheme := range []string{"https://", "http://"} {
			resp, err := client.Get(scheme + h)
			if err == nil {
				fmt.Printf("%d %s%s\n", resp.StatusCode, scheme, h)
				resp.Body.Close()
				return
			}
		}
	})
}
