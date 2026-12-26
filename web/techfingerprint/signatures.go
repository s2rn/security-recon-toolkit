package main

import "strings"

var headerHints = map[string]string{
	"x-powered-by": "",
	"server":       "",
}

var bodyHints = map[string]string{
	"wp-content":           "WordPress",
	"wp-includes":          "WordPress",
	"/sites/default/files": "Drupal",
	"laravel_session":      "Laravel",
	"csrfmiddlewaretoken":  "Django",
	"__next":               "Next.js",
	"ng-version":           "Angular",
	"data-reactroot":       "React",
}

var cookieHints = map[string]string{
	"phpsessid":       "PHP",
	"jsessionid":      "Java/JSP",
	"asp.net_sessionid": "ASP.NET",
	"laravel_session": "Laravel",
}

func matchBody(body string) []string {
	lower := strings.ToLower(body)
	var out []string
	for marker, name := range bodyHints {
		if strings.Contains(lower, strings.ToLower(marker)) {
			out = append(out, name)
		}
	}
	return out
}

func matchCookies(cookies []string) []string {
	var out []string
	for _, c := range cookies {
		lower := strings.ToLower(c)
		for marker, name := range cookieHints {
			if strings.Contains(lower, marker) {
				out = append(out, name)
			}
		}
	}
	return out
}
