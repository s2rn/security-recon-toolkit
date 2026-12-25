package out

import (
	"fmt"
	"os"
)

func Line(format string, args ...any) {
	fmt.Printf(format+"\n", args...)
}

func Fatal(err error) {
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
