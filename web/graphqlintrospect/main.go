package main

import (
	"fmt"
	"os"
)

func main() {
	c := parseFlags()
	if c.url == "" {
		fmt.Fprintln(os.Stderr, "usage: graphqlintrospect -url http://host/graphql")
		os.Exit(1)
	}

	parsed, status, err := probe(c.url)
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
	fmt.Printf("status: %d\n", status)

	data, ok := parsed["data"].(map[string]interface{})
	if !ok {
		fmt.Println("introspection appears disabled (no 'data' field returned)")
		return
	}
	schema, ok := data["__schema"].(map[string]interface{})
	if !ok {
		fmt.Println("introspection appears disabled (no __schema in response)")
		return
	}
	types, _ := schema["types"].([]interface{})
	fmt.Printf("INTROSPECTION ENABLED -- %d types exposed\n", len(types))
	limit := 10
	for i, t := range types {
		if i >= limit {
			fmt.Println("...")
			break
		}
		if m, ok := t.(map[string]interface{}); ok {
			fmt.Println("  type:", m["name"])
		}
	}
}
