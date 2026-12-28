provider "aws" {
  access_key = "AKIAIOSFODNN7EXAMPLE"
  secret_key = "wJalrXUtnFEMI/K7MDENG/bPxRfiCYEXAMPLEKEY"
  region     = "us-east-1"
}

resource "aws_db_instance" "main" {
  username = "admin"
  password = "SuperSecret123!"
}

resource "aws_instance" "web" {
  instance_type = "t3.micro"
  tags = {
    Name = "web-server"
  }
}
