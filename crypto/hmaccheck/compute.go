package main

import (
	"crypto/hmac"
	"crypto/sha1"
	"crypto/sha256"
	"crypto/sha512"
	"encoding/hex"
	"hash"
)

func newHasher(algo string) func() hash.Hash {
	switch algo {
	case "sha1":
		return sha1.New
	case "sha512":
		return sha512.New
	default:
		return sha256.New
	}
}

func computeHMAC(message, key, algo string) string {
	h := hmac.New(newHasher(algo), []byte(key))
	h.Write([]byte(message))
	return hex.EncodeToString(h.Sum(nil))
}

func verify(message, key, algo, given string) bool {
	expected := computeHMAC(message, key, algo)
	return hmac.Equal([]byte(expected), []byte(given))
}
