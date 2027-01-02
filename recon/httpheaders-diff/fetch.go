package main

import (
	"net/http"
	"sort"
)

func fetchHeaders(url string) (map[string]string, int, error) {
	resp, err := http.Get(url)
	if err != nil {
		return nil, 0, err
	}
	defer resp.Body.Close()

	out := make(map[string]string)
	for k, v := range resp.Header {
		if len(v) > 0 {
			out[k] = v[0]
		}
	}
	return out, resp.StatusCode, nil
}

func sortedKeys(m map[string]string) []string {
	keys := make([]string, 0, len(m))
	for k := range m {
		keys = append(keys, k)
	}
	sort.Strings(keys)
	return keys
}
