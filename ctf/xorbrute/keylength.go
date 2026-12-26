package main

func hamming(a, b []byte) int {
	n := len(a)
	if len(b) < n {
		n = len(b)
	}
	dist := 0
	for i := 0; i < n; i++ {
		x := a[i] ^ b[i]
		for x != 0 {
			dist += int(x & 1)
			x >>= 1
		}
	}
	return dist
}

func likelyKeyLengths(data []byte, maxLen int) []int {
	type scored struct {
		length int
		score  float64
	}
	var scores []scored
	for keyLen := 2; keyLen <= maxLen && keyLen*4 < len(data); keyLen++ {
		var total float64
		blocks := 0
		for i := 0; i+2*keyLen <= len(data); i += keyLen {
			d := hamming(data[i:i+keyLen], data[i+keyLen:i+2*keyLen])
			total += float64(d) / float64(keyLen)
			blocks++
		}
		if blocks > 0 {
			scores = append(scores, scored{length: keyLen, score: total / float64(blocks)})
		}
	}
	for i := 0; i < len(scores); i++ {
		for j := i + 1; j < len(scores); j++ {
			if scores[j].score < scores[i].score {
				scores[i], scores[j] = scores[j], scores[i]
			}
		}
	}
	var out []int
	for i, s := range scores {
		if i >= 5 {
			break
		}
		out = append(out, s.length)
	}
	return out
}
