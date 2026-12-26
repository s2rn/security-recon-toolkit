package main

import (
	"io"
	"net/http"
	"time"
	"toolkit/lib/httpclient"
)

func fetch(target string) (http.Header, string, error) {
	client := httpclient.New(6 * time.Second)
	resp, err := client.Get(target)
	if err != nil {
		return nil, "", err
	}
	defer resp.Body.Close()
	body, err := io.ReadAll(io.LimitReader(resp.Body, 200*1024))
	return resp.Header, string(body), err
}
