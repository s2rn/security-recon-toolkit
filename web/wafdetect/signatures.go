package main

var wafHeaders = map[string]string{
	"cf-ray":               "Cloudflare",
	"x-sucuri-id":          "Sucuri",
	"x-sucuri-cache":       "Sucuri",
	"x-akamai-request-id":  "Akamai",
	"x-iinfo":              "Incapsula",
	"x-cdn":                "Generic CDN/WAF",
	"server-timing":        "Possible WAF (timing header)",
}

var wafServerTokens = map[string]string{
	"cloudflare":       "Cloudflare",
	"akamaighost":      "Akamai",
	"airee":            "Airee",
	"bigip":            "F5 BIG-IP",
	"sucuri/cloudproxy": "Sucuri",
}
