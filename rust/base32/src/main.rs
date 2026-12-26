use std::env;
use std::io::{self, Read, Write};

const ALPHABET: &[u8] = b"ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";

fn encode(data: &[u8]) -> String {
    let mut out = String::new();
    let mut bits: u32 = 0;
    let mut bit_count = 0;

    for &byte in data {
        bits = (bits << 8) | byte as u32;
        bit_count += 8;
        while bit_count >= 5 {
            bit_count -= 5;
            let idx = ((bits >> bit_count) & 0x1F) as usize;
            out.push(ALPHABET[idx] as char);
        }
    }
    if bit_count > 0 {
        let idx = ((bits << (5 - bit_count)) & 0x1F) as usize;
        out.push(ALPHABET[idx] as char);
    }
    while out.len() % 8 != 0 {
        out.push('=');
    }
    out
}

fn decode(input: &str) -> Vec<u8> {
    let mut out = Vec::new();
    let mut bits: u32 = 0;
    let mut bit_count = 0;

    for c in input.trim_end_matches('=').bytes() {
        let val = match ALPHABET.iter().position(|&x| x == c.to_ascii_uppercase()) {
            Some(v) => v as u32,
            None => continue,
        };
        bits = (bits << 5) | val;
        bit_count += 5;
        if bit_count >= 8 {
            bit_count -= 8;
            out.push(((bits >> bit_count) & 0xFF) as u8);
        }
    }
    out
}

fn main() {
    let args: Vec<String> = env::args().collect();
    let mode = args.get(1).map(|s| s.as_str()).unwrap_or("encode");

    let mut input = Vec::new();
    io::stdin().read_to_end(&mut input).unwrap();

    if mode == "decode" {
        let text = String::from_utf8_lossy(&input).trim().to_string();
        io::stdout().write_all(&decode(&text)).unwrap();
    } else {
        println!("{}", encode(&input));
    }
}
