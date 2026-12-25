package main

import (
	"net/http"
	"time"
	"toolkit/lib/httpclient"
)

func allowedMethods(target string) (string, error) {
	req, err := http.NewRequest("OPTIONS", target, nil)
	if err != nil {
		return "", err
	}
	client := httpclient.New(5 * time.Second)
	resp, err := client.Do(req)
	if err != nil {
		return "", err
	}
	defer resp.Body.Close()
	return resp.Header.Get("Allow"), nil
}
