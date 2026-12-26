package main

import (
	"net/http"
	"net/url"
	"strings"
	"time"
)

type hop struct {
	url    string
	status int
	host   string
}

func follow(start string, max int) ([]hop, bool) {
	client := &http.Client{
		Timeout: 6 * time.Second,
		CheckRedirect: func(req *http.Request, via []*http.Request) error {
			return http.ErrUseLastResponse
		},
	}

	current := start
	var hops []hop
	openRedirect := false
	var firstHost string

	for i := 0; i < max; i++ {
		resp, err := client.Get(current)
		if err != nil {
			break
		}
		u, _ := url.Parse(current)
		if i == 0 {
			firstHost = u.Host
		}
		hops = append(hops, hop{url: current, status: resp.StatusCode, host: u.Host})
		resp.Body.Close()

		if resp.StatusCode < 300 || resp.StatusCode >= 400 {
			break
		}
		loc := resp.Header.Get("Location")
		if loc == "" {
			break
		}
		next, err := u.Parse(loc)
		if err != nil {
			break
		}
		if next.Host != "" && next.Host != firstHost && !strings.HasSuffix(next.Host, "."+firstHost) {
			openRedirect = true
		}
		current = next.String()
	}
	return hops, openRedirect
}
