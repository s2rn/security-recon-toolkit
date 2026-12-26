package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.path == "" {
		fmt.Fprintln(os.Stderr, "usage: lsbextract -file <image.bmp> [-bits 1] [-channel all|r|g|b]")
		os.Exit(1)
	}

	img, err := loadBMP(c.path)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	data := extractLSB(img, c.bits, c.channel)
	os.Stdout.Write(data)
}
