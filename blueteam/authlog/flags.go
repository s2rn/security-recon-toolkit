package main

import (
	"flag"
	"time"
)

type config struct {
	logfile   string
	threshold int
	window    time.Duration
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.logfile, "log", "blueteam/authlog/sample-auth.log", "")
	flag.IntVar(&c.threshold, "threshold", 5, "")
	flag.DurationVar(&c.window, "window", 60*time.Second, "")
	flag.Parse()
	return c
}
