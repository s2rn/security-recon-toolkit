package main

import (
	"encoding/base64"
	"io"
	"os"
)

func encode(r io.Reader, w io.Writer) error {
	data, err := io.ReadAll(r)
	if err != nil {
		return err
	}
	_, err = w.Write([]byte(base64.StdEncoding.EncodeToString(data)))
	return err
}

func decode(r io.Reader, w io.Writer) error {
	data, err := io.ReadAll(r)
	if err != nil {
		return err
	}
	out, err := base64.StdEncoding.DecodeString(string(data))
	if err != nil {
		return err
	}
	_, err = w.Write(out)
	return err
}

func run(c config) error {
	if c.decode {
		return decode(os.Stdin, os.Stdout)
	}
	return encode(os.Stdin, os.Stdout)
}
