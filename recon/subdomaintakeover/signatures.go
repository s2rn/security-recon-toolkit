package main

import "strings"

type service struct {
	cnameSuffix string
	fingerprint string
	name        string
}

var services = []service{
	{"github.io", "There isn't a GitHub Pages site here", "GitHub Pages"},
	{"herokuapp.com", "no such app", "Heroku"},
	{"s3.amazonaws.com", "NoSuchBucket", "AWS S3"},
	{"azurewebsites.net", "Web App - Unavailable", "Azure App Service"},
	{"readme.io", "Project doesnt exist", "ReadMe.io"},
	{"surge.sh", "project not found", "Surge.sh"},
	{"shopify.com", "Sorry, this shop is currently unavailable", "Shopify"},
	{"wordpress.com", "Do you want to register", "WordPress.com"},
	{"fastly.net", "Fastly error: unknown domain", "Fastly"},
}

func matchService(cname string) *service {
	lower := strings.ToLower(cname)
	for i := range services {
		if strings.HasSuffix(lower, services[i].cnameSuffix) {
			return &services[i]
		}
	}
	return nil
}
