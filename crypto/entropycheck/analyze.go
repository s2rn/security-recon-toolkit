package main

import "math"

type verdict struct {
	length      int
	hasLower    bool
	hasUpper    bool
	hasDigit    bool
	hasSymbol   bool
	charsetSize int
	bitsEntropy float64
	strength    string
}

func analyze(s string) verdict {
	v := verdict{length: len(s)}
	for _, r := range s {
		switch {
		case r >= 'a' && r <= 'z':
			v.hasLower = true
		case r >= 'A' && r <= 'Z':
			v.hasUpper = true
		case r >= '0' && r <= '9':
			v.hasDigit = true
		default:
			v.hasSymbol = true
		}
	}

	if v.hasLower {
		v.charsetSize += 26
	}
	if v.hasUpper {
		v.charsetSize += 26
	}
	if v.hasDigit {
		v.charsetSize += 10
	}
	if v.hasSymbol {
		v.charsetSize += 32
	}
	if v.charsetSize == 0 {
		v.charsetSize = 1
	}

	v.bitsEntropy = float64(v.length) * math.Log2(float64(v.charsetSize))

	switch {
	case v.bitsEntropy < 28:
		v.strength = "very weak"
	case v.bitsEntropy < 36:
		v.strength = "weak"
	case v.bitsEntropy < 60:
		v.strength = "reasonable"
	case v.bitsEntropy < 128:
		v.strength = "strong"
	default:
		v.strength = "very strong"
	}
	return v
}
