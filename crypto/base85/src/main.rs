use std::env;
use std::io::{self, Read, Write};

const CHARSET: &[u8; 85] = b"!\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstu";

fn encode(data: &[u8]) -> String {
    let mut out = String::new();
    for chunk in data.chunks(4) {
        let mut buf = [0u8; 4];
        buf[..chunk.len()].copy_from_slice(chunk);
        let value = u32::from_be_bytes(buf) as u64;

        let mut digits = [0u8; 5];
        let mut v = value;
        for i in (0..5).rev() {
            digits[i] = CHARSET[(v % 85) as usize];
            v /= 85;
        }

        let emit = chunk.len() + 1;
        out.push_str(std::str::from_utf8(&digits[..emit]).unwrap());
    }
    out
}

fn decode(text: &str) -> Vec<u8> {
    let mut rev = [255u8; 256];
    for (i, &c) in CHARSET.iter().enumerate() {
        rev[c as usize] = i as u8;
    }

    let bytes: Vec<u8> = text.bytes().filter(|&b| rev[b as usize] != 255).collect();
    let mut out = Vec::new();

    for chunk in bytes.chunks(5) {
        let mut value: u64 = 0;
        let mut count = 0;
        for &b in chunk {
            value = value * 85 + rev[b as usize] as u64;
            count += 1;
        }
        for _ in count..5 {
            value = value * 85 + 84;
        }
        let be = (value as u32).to_be_bytes();
        let take = if count == 5 { 4 } else { count - 1 };
        out.extend_from_slice(&be[..take]);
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
