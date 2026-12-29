package main

import (
	"bytes"
	"encoding/json"
	"io"
	"net/http"
	"time"
)

const introspectionQuery = `{"query":"query{__schema{types{name}}}"}`

func probe(url string) (map[string]interface{}, int, error) {
	client := &http.Client{Timeout: 6 * time.Second}
	req, err := http.NewRequest("POST", url, bytes.NewBufferString(introspectionQuery))
	if err != nil {
		return nil, 0, err
	}
	req.Header.Set("Content-Type", "application/json")

	resp, err := client.Do(req)
	if err != nil {
		return nil, 0, err
	}
	defer resp.Body.Close()

	body, err := io.ReadAll(resp.Body)
	if err != nil {
		return nil, resp.StatusCode, err
	}

	var parsed map[string]interface{}
	json.Unmarshal(body, &parsed)
	return parsed, resp.StatusCode, nil
}
