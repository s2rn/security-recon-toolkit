package main

import (
	"net/http"
	"time"
	"toolkit/lib/color"
	"toolkit/lib/httpclient"
)

func check(c config) (string, bool, error) {
	req, err := http.NewRequest("GET", c.target, nil)
	if err != nil {
		return "", false, err
	}
	req.Header.Set("Origin", c.origin)

	client := httpclient.New(5 * time.Second)
	resp, err := client.Do(req)
	if err != nil {
		return "", false, err
	}
	defer resp.Body.Close()

	allow := resp.Header.Get("Access-Control-Allow-Origin")
	reflects := allow == c.origin
	label := allow
	if reflects {
		label = color.Red(allow)
	} else if allow != "" {
		label = color.Green(allow)
	}
	return label, reflects, nil
}
