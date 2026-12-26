package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.path == "" {
		fmt.Fprintln(os.Stderr, "usage: pngcheck -file <path.png>")
		os.Exit(1)
	}

	chunks, lastPos, err := parsePNG(c.path)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	for _, ch := range chunks {
		status := "ok"
		if !ch.crcOK {
			status = "CRC MISMATCH"
		}
		fmt.Printf("offset=%d type=%s length=%d crc=%s\n", ch.offset, ch.ctype, ch.length, status)
	}

	info, _ := os.Stat(c.path)
	if info != nil && int(info.Size()) > lastPos {
		fmt.Printf("trailing data after IEND: %d bytes\n", int(info.Size())-lastPos)
	}
}
