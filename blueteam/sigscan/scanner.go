package main

import (
	"fmt"
	"os"
	"path/filepath"
	"strings"
)

func scanFile(path string, sigs []signature) {
	data, err := os.ReadFile(path)
	if err != nil {
		return
	}
	content := string(data)
	for _, s := range sigs {
		if strings.Contains(content, s.pattern) {
			fmt.Printf("%s: %s\n", path, s.name)
		}
	}
}

func scanTree(root string, sigs []signature) error {
	return filepath.Walk(root, func(path string, info os.FileInfo, err error) error {
		if err != nil || info.IsDir() {
			return nil
		}
		if info.Size() > 20*1024*1024 {
			return nil
		}
		scanFile(path, sigs)
		return nil
	})
}
