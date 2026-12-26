package main

import "flag"

type config struct {
	logfile  string
	patterns string
	context  int
}

func parseFlags() config {
	var c config
	flag.StringVar(&c.logfile, "log", "", "")
	flag.StringVar(&c.patterns, "patterns", "blueteam/logwatch/ioc-patterns.txt", "")
	flag.IntVar(&c.context, "context", 0, "")
	flag.Parse()
	return c
}
