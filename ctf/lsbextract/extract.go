package main

func extractLSB(img *bmpImage, bits int, channel string) []byte {
	channels := map[string][]int{
		"all": {0, 1, 2},
		"b":   {0},
		"g":   {1},
		"r":   {2},
	}
	idx, ok := channels[channel]
	if !ok {
		idx = channels["all"]
	}

	bytesPerPixel := img.bpp / 8
	var bitStream []byte
	for i := 0; i+bytesPerPixel <= len(img.pixels); i += bytesPerPixel {
		for _, c := range idx {
			v := img.pixels[i+c]
			for b := 0; b < bits; b++ {
				bitStream = append(bitStream, (v>>uint(b))&1)
			}
		}
	}

	var out []byte
	for i := 0; i+8 <= len(bitStream); i += 8 {
		var b byte
		for j := 0; j < 8; j++ {
			b |= bitStream[i+j] << uint(j)
		}
		out = append(out, b)
	}
	return out
}
