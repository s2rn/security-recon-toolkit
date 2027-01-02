package main

import (
	"net/http"
	"regexp"
	"strconv"
	"strings"
)

var maxAgeRe = regexp.MustCompile(`max-age=(\d+)`)

type hstsResult struct {
	present    bool
	maxAge     int
	includeSub bool
	preload    bool
}

func checkHSTS(url string) (hstsResult, int, error) {
	client := &http.Client{
		CheckRedirect: func(req *http.Request, via []*http.Request) error {
			return http.ErrUseLastResponse
		},
	}
	resp, err := client.Get(url)
	if err != nil {
		return hstsResult{}, 0, err
	}
	defer resp.Body.Close()

	header := resp.Header.Get("Strict-Transport-Security")
	var r hstsResult
	if header == "" {
		return r, resp.StatusCode, nil
	}

	r.present = true
	if m := maxAgeRe.FindStringSubmatch(header); m != nil {
		r.maxAge, _ = strconv.Atoi(m[1])
	}
	r.includeSub = strings.Contains(strings.ToLower(header), "includesubdomains")
	r.preload = strings.Contains(strings.ToLower(header), "preload")
	return r, resp.StatusCode, nil
}
