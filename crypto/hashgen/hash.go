package main

import (
	"crypto/md5"
	"crypto/sha1"
	"crypto/sha256"
	"crypto/sha512"
	"encoding/hex"
	"io"
	"os"
)

func hashFile(path, algo string) (string, error) {
	var r io.Reader
	if path == "" {
		r = os.Stdin
	} else {
		f, err := os.Open(path)
		if err != nil {
			return "", err
		}
		defer f.Close()
		r = f
	}

	switch algo {
	case "md5":
		h := md5.New()
		io.Copy(h, r)
		return hex.EncodeToString(h.Sum(nil)), nil
	case "sha1":
		h := sha1.New()
		io.Copy(h, r)
		return hex.EncodeToString(h.Sum(nil)), nil
	case "sha512":
		h := sha512.New()
		io.Copy(h, r)
		return hex.EncodeToString(h.Sum(nil)), nil
	default:
		h := sha256.New()
		io.Copy(h, r)
		return hex.EncodeToString(h.Sum(nil)), nil
	}
}
