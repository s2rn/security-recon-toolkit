package main

import "io"

func xorStream(r io.Reader, w io.Writer, key []byte) error {
	buf := make([]byte, 4096)
	pos := 0
	for {
		n, err := r.Read(buf)
		if n > 0 {
			out := make([]byte, n)
			for i := 0; i < n; i++ {
				out[i] = buf[i] ^ key[pos%len(key)]
				pos++
			}
			w.Write(out)
		}
		if err == io.EOF {
			return nil
		}
		if err != nil {
			return err
		}
	}
}
