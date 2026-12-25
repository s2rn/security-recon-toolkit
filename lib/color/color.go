package color

import "fmt"

func Green(s string) string {
	return fmt.Sprintf("\x1b[32m%s\x1b[0m", s)
}

func Red(s string) string {
	return fmt.Sprintf("\x1b[31m%s\x1b[0m", s)
}

func Yellow(s string) string {
	return fmt.Sprintf("\x1b[33m%s\x1b[0m", s)
}
