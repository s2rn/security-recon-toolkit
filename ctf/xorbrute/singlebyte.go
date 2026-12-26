package main

type candidate struct {
	key   byte
	score float64
	text  string
}

func xorByte(data []byte, key byte) []byte {
	out := make([]byte, len(data))
	for i, b := range data {
		out[i] = b ^ key
	}
	return out
}

func englishScore(data []byte) float64 {
	freq := map[byte]float64{
		'e': 12.7, 't': 9.1, 'a': 8.2, 'o': 7.5, 'i': 7.0, 'n': 6.7,
		's': 6.3, 'h': 6.1, 'r': 6.0, 'd': 4.3, 'l': 4.0, ' ': 13.0,
	}
	var score float64
	for _, b := range data {
		lower := b
		if lower >= 'A' && lower <= 'Z' {
			lower += 32
		}
		if lower < 32 || lower > 126 {
			score -= 5
			continue
		}
		score += freq[lower]
	}
	return score
}

func bruteSingleByte(data []byte, crib string) []candidate {
	var results []candidate
	for k := 0; k < 256; k++ {
		out := xorByte(data, byte(k))
		if crib != "" && !contains(out, crib) {
			continue
		}
		results = append(results, candidate{key: byte(k), score: englishScore(out), text: string(out)})
	}
	return results
}

func contains(data []byte, crib string) bool {
	s := string(data)
	for i := 0; i+len(crib) <= len(s); i++ {
		if s[i:i+len(crib)] == crib {
			return true
		}
	}
	return false
}
