use std::env;
use std::fs;
use std::fs::OpenOptions;
use std::io::{Seek, SeekFrom, Write};

fn view(path: &str, offset: usize, length: usize) {
    let data = fs::read(path).expect("cannot read file");
    let end = (offset + length).min(data.len());
    if offset >= data.len() {
        println!("offset is beyond end of file (size {})", data.len());
        return;
    }
    let slice = &data[offset..end];

    for (row, chunk) in slice.chunks(16).enumerate() {
        let addr = offset + row * 16;
        let hex: Vec<String> = chunk.iter().map(|b| format!("{:02x}", b)).collect();
        let ascii: String = chunk
            .iter()
            .map(|&b| if (0x20..=0x7e).contains(&b) { b as char } else { '.' })
            .collect();
        println!("{:08x}  {:<48}  {}", addr, hex.join(" "), ascii);
    }
}

fn patch(path: &str, offset: usize, hex_bytes: &str) {
    let bytes: Vec<u8> = (0..hex_bytes.len())
        .step_by(2)
        .map(|i| u8::from_str_radix(&hex_bytes[i..i + 2], 16).expect("invalid hex byte"))
        .collect();

    let mut f = OpenOptions::new().write(true).open(path).expect("cannot open for writing");
    f.seek(SeekFrom::Start(offset as u64)).expect("seek failed");
    f.write_all(&bytes).expect("write failed");
    println!("patched {} byte(s) at offset {}", bytes.len(), offset);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 4 {
        eprintln!("usage:");
        eprintln!("  hexpatch view <file> <offset> [length]");
        eprintln!("  hexpatch patch <file> <offset> <hex-bytes>");
        std::process::exit(1);
    }

    let mode = &args[1];
    let path = &args[2];
    let offset: usize = args[3].parse().expect("invalid offset");

    match mode.as_str() {
        "view" => {
            let length: usize = args.get(4).map(|s| s.parse().unwrap_or(64)).unwrap_or(64);
            view(path, offset, length);
        }
        "patch" => {
            let hex_bytes = args.get(4).expect("hex bytes required for patch mode");
            patch(path, offset, hex_bytes);
        }
        _ => {
            eprintln!("unknown mode: {}", mode);
            std::process::exit(1);
        }
    }
}
