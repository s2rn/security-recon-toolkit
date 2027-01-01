package main

import (
	"bufio"
	"fmt"
	"io"
	"net"
	"net/http"
	"os"
	"strings"
	"time"
)

func checkOne(domain string) {
	cname, err := net.LookupCNAME(domain)
	cname = strings.TrimSuffix(cname, ".")
	if err != nil || cname == "" || strings.EqualFold(cname, domain) {
		fmt.Printf("%-35s no CNAME (likely A record or nonexistent)\n", domain)
		return
	}

	svc := matchService(cname)
	if svc == nil {
		fmt.Printf("%-35s CNAME -> %s (no known takeover signature for this provider)\n", domain, cname)
		return
	}

	client := &http.Client{Timeout: 6 * time.Second}
	resp, err := client.Get("http://" + domain + "/")
	if err != nil {
		fmt.Printf("%-35s CNAME -> %s (%s) -- request failed: %v\n", domain, cname, svc.name, err)
		return
	}
	defer resp.Body.Close()
	body, _ := io.ReadAll(io.LimitReader(resp.Body, 64*1024))

	if strings.Contains(string(body), svc.fingerprint) {
		fmt.Printf("%-35s CNAME -> %s (%s) -- POSSIBLE TAKEOVER (fingerprint matched)\n", domain, cname, svc.name)
	} else {
		fmt.Printf("%-35s CNAME -> %s (%s) -- fingerprint not matched, likely still claimed\n", domain, cname, svc.name)
	}
}

func main() {
	c := parseFlags()
	if c.list == "" {
		fmt.Fprintln(os.Stderr, "usage: subdomaintakeover -list domains.txt")
		os.Exit(1)
	}

	f, err := os.Open(c.list)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	defer f.Close()

	sc := bufio.NewScanner(f)
	for sc.Scan() {
		domain := strings.TrimSpace(sc.Text())
		if domain != "" {
			checkOne(domain)
		}
	}
}
