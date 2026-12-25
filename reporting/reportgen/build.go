package main

import (
	"fmt"
	"os"
	"strings"
	"time"
)

func build(c config, lines []string) error {
	w, err := os.Create(c.out)
	if err != nil {
		return err
	}
	defer w.Close()

	fmt.Fprintf(w, "%s\n", c.title)
	fmt.Fprintf(w, "Target: %s\n", c.target)
	fmt.Fprintf(w, "Generated: %s\n", time.Now().UTC().Format(time.RFC3339))
	fmt.Fprintf(w, "%s\n\n", strings.Repeat("=", 40))
	for i, l := range lines {
		fmt.Fprintf(w, "[%02d] %s\n", i+1, l)
	}
	return nil
}
