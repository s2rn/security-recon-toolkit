use std::env;

fn beaufort(text: &str, key: &str) -> String {
    let key_bytes: Vec<u8> = key.to_lowercase().bytes().filter(|b| b.is_ascii_lowercase()).collect();
    if key_bytes.is_empty() {
        return text.to_string();
    }

    let mut out = String::new();
    let mut ki = 0;
    for c in text.chars() {
        let base: Option<u8> = if c.is_ascii_uppercase() {
            Some(b'A')
        } else if c.is_ascii_lowercase() {
            Some(b'a')
        } else {
            None
        };

        match base {
            Some(base) => {
                let p = c as u8 - base;
                let k = key_bytes[ki % key_bytes.len()] - b'a';
                let cipher = ((26 + k as i16 - p as i16) % 26) as u8;
                out.push((base + cipher) as char);
                ki += 1;
            }
            None => out.push(c),
        }
    }
    out
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 3 {
        eprintln!("usage: beaufort <text> <key>");
        eprintln!("note: beaufort encryption and decryption are the same operation (self-reciprocal cipher)");
        std::process::exit(1);
    }

    println!("{}", beaufort(&args[1], &args[2]));
}
