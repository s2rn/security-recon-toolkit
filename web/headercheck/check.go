package main

import "net/http"

var expected = []string{
	"Content-Security-Policy",
	"Strict-Transport-Security",
	"X-Frame-Options",
	"X-Content-Type-Options",
	"Referrer-Policy",
	"Permissions-Policy",
}

func fetch(url string) (*http.Response, error) {
	client := &http.Client{}
	return client.Get(url)
}
