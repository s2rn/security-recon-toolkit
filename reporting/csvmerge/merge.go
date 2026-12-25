package main

import (
	"bufio"
	"encoding/csv"
	"os"
	"path/filepath"
	"strconv"
)

func merge(files []string, out string) error {
	w, err := os.Create(out)
	if err != nil {
		return err
	}
	defer w.Close()
	cw := csv.NewWriter(w)
	defer cw.Flush()

	cw.Write([]string{"id", "source", "line"})
	id := 1
	for _, path := range files {
		f, err := os.Open(path)
		if err != nil {
			continue
		}
		sc := bufio.NewScanner(f)
		for sc.Scan() {
			cw.Write([]string{strconv.Itoa(id), filepath.Base(path), sc.Text()})
			id++
		}
		f.Close()
	}
	return nil
}
