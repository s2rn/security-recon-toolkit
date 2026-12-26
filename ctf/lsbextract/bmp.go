package main

import (
	"encoding/binary"
	"errors"
	"os"
)

type bmpImage struct {
	pixels []byte
	width  int
	height int
	bpp    int
}

func loadBMP(path string) (*bmpImage, error) {
	data, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	if len(data) < 54 || data[0] != 'B' || data[1] != 'M' {
		return nil, errors.New("not a BMP file")
	}

	dataOffset := binary.LittleEndian.Uint32(data[10:14])
	width := int(int32(binary.LittleEndian.Uint32(data[18:22])))
	height := int(int32(binary.LittleEndian.Uint32(data[22:26])))
	bpp := int(binary.LittleEndian.Uint16(data[28:30]))

	if bpp != 24 && bpp != 32 {
		return nil, errors.New("only 24 or 32 bpp BMP supported")
	}

	return &bmpImage{
		pixels: data[dataOffset:],
		width:  width,
		height: height,
		bpp:    bpp,
	}, nil
}
