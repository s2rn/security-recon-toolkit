package main

import (
	"fmt"
	"net/http"
)

func audit(target string) error {
	resp, err := http.Get(target)
	if err != nil {
		return err
	}
	defer resp.Body.Close()
	for _, ck := range resp.Cookies() {
		fmt.Printf("name=%s secure=%v httponly=%v samesite=%v\n", ck.Name, ck.Secure, ck.HttpOnly, ck.SameSite)
	}
	return nil
}
