package main

import (
	"encoding/base64"
	"errors"
	"strings"
)

func decodeSegment(seg string) (string, error) {
	for len(seg)%4 != 0 {
		seg += "="
	}
	data, err := base64.URLEncoding.DecodeString(seg)
	return string(data), err
}

func decodeJWT(token string) (string, string, error) {
	parts := strings.Split(token, ".")
	if len(parts) < 2 {
		return "", "", errors.New("not a jwt")
	}
	header, err := decodeSegment(parts[0])
	if err != nil {
		return "", "", err
	}
	payload, err := decodeSegment(parts[1])
	if err != nil {
		return "", "", err
	}
	return header, payload, nil
}
