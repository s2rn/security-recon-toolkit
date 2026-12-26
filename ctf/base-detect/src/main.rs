use std::env;

fn is_hex(s: &str) -> bool {
    !s.is_empty() && s.len() % 2 == 0 && s.chars().all(|c| c.is_ascii_hexdigit())
}

fn is_base64(s: &str) -> bool {
    let body = s.trim_end_matches('=');
    !body.is_empty()
        && s.len() % 4 == 0
        && body.chars().all(|c| c.is_ascii_alphanumeric() || c == '+' || c == '/')
}

fn is_base32(s: &str) -> bool {
    let body = s.trim_end_matches('=');
    !body.is_empty()
        && s.len() % 8 == 0
        && body.chars().all(|c| ('A'..='Z').contains(&c) || ('2'..='7').contains(&c))
}

fn is_base58(s: &str) -> bool {
    !s.is_empty() && s.chars().all(|c| "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz".contains(c))
}

fn is_binary(s: &str) -> bool {
    !s.is_empty() && s.len() % 8 == 0 && s.chars().all(|c| c == '0' || c == '1')
}

fn decode_hex(s: &str) -> Option<String> {
    let bytes: Option<Vec<u8>> = (0..s.len())
        .step_by(2)
        .map(|i| u8::from_str_radix(&s[i..i + 2], 16).ok())
        .collect();
    bytes.map(|b| String::from_utf8_lossy(&b).to_string())
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("usage: basedetect <string>");
        std::process::exit(1);
    }
    let input = args[1].trim();

    let mut matches = Vec::new();
    if is_binary(input) {
        matches.push("binary");
    }
    if is_hex(input) {
        matches.push("hex");
    }
    if is_base64(input) {
        matches.push("base64");
    }
    if is_base32(input) {
        matches.push("base32");
    }
    if is_base58(input) {
        matches.push("base58");
    }

    if matches.is_empty() {
        println!("no known encoding matched");
        return;
    }

    for m in &matches {
        println!("possible: {}", m);
    }

    if matches.contains(&"hex") {
        if let Some(decoded) = decode_hex(input) {
            println!("hex-decoded: {}", decoded);
        }
    }
}
