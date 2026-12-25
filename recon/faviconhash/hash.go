package main

import (
	"crypto/md5"
	"encoding/hex"
	"io"
	"net/http"
	"strings"
)

func faviconHash(base string) (string, error) {
	url := strings.TrimRight(base, "/") + "/favicon.ico"
	resp, err := http.Get(url)
	if err != nil {
		return "", err
	}
	defer resp.Body.Close()
	data, err := io.ReadAll(resp.Body)
	if err != nil {
		return "", err
	}
	sum := md5.Sum(data)
	return hex.EncodeToString(sum[:]), nil
}
