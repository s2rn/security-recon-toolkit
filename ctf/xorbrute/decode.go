package main

import (
	"encoding/base64"
	"encoding/hex"
)

func decodeInput(data, format string) ([]byte, error) {
	if format == "base64" {
		return base64.StdEncoding.DecodeString(data)
	}
	return hex.DecodeString(data)
}
