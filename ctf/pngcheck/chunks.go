package main

import (
	"encoding/binary"
	"errors"
	"os"
)

var pngSignature = []byte{0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A}

type chunk struct {
	offset  int
	ctype   string
	length  uint32
	crcOK   bool
}

func parsePNG(path string) ([]chunk, int, error) {
	data, err := os.ReadFile(path)
	if err != nil {
		return nil, 0, err
	}
	if len(data) < 8 || string(data[:8]) != string(pngSignature) {
		return nil, 0, errors.New("not a PNG file")
	}

	var chunks []chunk
	pos := 8
	for pos+8 <= len(data) {
		length := binary.BigEndian.Uint32(data[pos : pos+4])
		ctype := string(data[pos+4 : pos+8])
		bodyStart := pos + 8
		bodyEnd := bodyStart + int(length)
		if bodyEnd+4 > len(data) {
			break
		}
		crcExpected := binary.BigEndian.Uint32(data[bodyEnd : bodyEnd+4])
		ok := checkCRC([]byte(ctype), data[bodyStart:bodyEnd], crcExpected)
		chunks = append(chunks, chunk{offset: pos, ctype: ctype, length: length, crcOK: ok})
		pos = bodyEnd + 4
		if ctype == "IEND" {
			break
		}
	}
	return chunks, pos, nil
}
