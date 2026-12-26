package main

import "hash/crc32"

func checkCRC(chunkType []byte, data []byte, expected uint32) bool {
	h := crc32.NewIEEE()
	h.Write(chunkType)
	h.Write(data)
	return h.Sum32() == expected
}
