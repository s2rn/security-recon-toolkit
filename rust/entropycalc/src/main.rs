use std::env;
use std::fs;
use std::io::{self, Read};

fn shannon_entropy(data: &[u8]) -> f64 {
    let mut counts = [0u64; 256];
    for &b in data {
        counts[b as usize] += 1;
    }
    let len = data.len() as f64;
    if len == 0.0 {
        return 0.0;
    }
    let mut entropy = 0.0;
    for &c in counts.iter() {
        if c == 0 {
            continue;
        }
        let p = c as f64 / len;
        entropy -= p * p.log2();
    }
    entropy
}

fn read_input(path: Option<&String>) -> io::Result<Vec<u8>> {
    match path {
        Some(p) => fs::read(p),
        None => {
            let mut buf = Vec::new();
            io::stdin().read_to_end(&mut buf)?;
            Ok(buf)
        }
    }
}

fn main() {
    let args: Vec<String> = env::args().collect();
    let path = args.get(1);
    match read_input(path) {
        Ok(data) => println!("{:.6}", shannon_entropy(&data)),
        Err(e) => {
            eprintln!("{}", e);
            std::process::exit(1);
        }
    }
}
