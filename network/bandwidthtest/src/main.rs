use std::env;
use std::io::Write;
use std::net::TcpStream;
use std::time::{Duration, Instant};

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 3 {
        eprintln!("usage: bandwidthtest <host> <port> [payload-mb]");
        std::process::exit(1);
    }

    let host = &args[1];
    let port = &args[2];
    let payload_mb: usize = args.get(3).map(|s| s.parse().unwrap_or(1)).unwrap_or(1);
    let payload_size = payload_mb * 1024 * 1024;

    let addr = format!("{}:{}", host, port);
    let mut stream = TcpStream::connect(&addr).expect("connect failed");
    stream.set_write_timeout(Some(Duration::from_secs(30))).ok();

    let chunk = vec![0x42u8; 65536];
    let start = Instant::now();
    let mut sent = 0usize;

    while sent < payload_size {
        let remaining = payload_size - sent;
        let n = remaining.min(chunk.len());
        match stream.write_all(&chunk[..n]) {
            Ok(_) => sent += n,
            Err(e) => {
                eprintln!("write failed after {} bytes: {}", sent, e);
                break;
            }
        }
    }

    let elapsed = start.elapsed();
    let secs = elapsed.as_secs_f64();
    let mbps = if secs > 0.0 { (sent as f64 / 1_000_000.0 * 8.0) / secs } else { 0.0 };

    println!("sent {} bytes to {} in {:.3}s", sent, addr, secs);
    println!("throughput: {:.2} Mbps", mbps);
}
