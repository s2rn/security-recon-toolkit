package main

import (
	"fmt"
	"os"
	"sort"
)

func main() {
	c := parseFlags()
	if c.input == "" {
		fmt.Fprintln(os.Stderr, "usage: xorbrute -data <hex|base64> [-format hex] [-crib text]")
		os.Exit(1)
	}

	data, err := decodeInput(c.input, c.format)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	results := bruteSingleByte(data, c.crib)
	sort.Slice(results, func(i, j int) bool { return results[i].score > results[j].score })

	limit := 5
	if len(results) < limit {
		limit = len(results)
	}
	for _, r := range results[:limit] {
		fmt.Printf("key=0x%02x score=%.1f text=%q\n", r.key, r.score, r.text)
	}

	lengths := likelyKeyLengths(data, 40)
	fmt.Printf("likely multi-byte key lengths: %v\n", lengths)
}
