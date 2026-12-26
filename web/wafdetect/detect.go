package main

import (
	"net/http"
	"net/url"
	"strings"
	"time"
	"toolkit/lib/httpclient"
)

func detect(target string) ([]string, error) {
	u, err := url.Parse(target)
	if err != nil {
		return nil, err
	}
	q := u.Query()
	q.Set("q", "' OR 1=1 --")
	u.RawQuery = q.Encode()

	req, err := http.NewRequest("GET", u.String(), nil)
	if err != nil {
		return nil, err
	}
	client := httpclient.New(6 * time.Second)
	resp, err := client.Do(req)
	if err != nil {
		return nil, err
	}
	defer resp.Body.Close()

	var found []string
	for h, name := range wafHeaders {
		if resp.Header.Get(h) != "" {
			found = append(found, name)
		}
	}
	server := strings.ToLower(resp.Header.Get("Server"))
	for token, name := range wafServerTokens {
		if strings.Contains(server, token) {
			found = append(found, name)
		}
	}
	return found, nil
}
