package main

import (
	"encoding/json"
	"os"
)

func saveBaseline(path string, hashes map[string]string) error {
	data, err := json.MarshalIndent(hashes, "", "  ")
	if err != nil {
		return err
	}
	return os.WriteFile(path, data, 0644)
}

func loadBaseline(path string) (map[string]string, error) {
	data, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	var hashes map[string]string
	err = json.Unmarshal(data, &hashes)
	return hashes, err
}
