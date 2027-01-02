use std::env;
use std::net::{Ipv4Addr, TcpStream};
use std::thread;
use std::time::{Duration, Instant};

fn expand_cidr(cidr: &str) -> Vec<Ipv4Addr> {
    let parts: Vec<&str> = cidr.split('/').collect();
    let base: Ipv4Addr = parts[0].parse().expect("invalid ip");
    let prefix: u32 = if parts.len() > 1 { parts[1].parse().unwrap_or(32) } else { 32 };

    let base_bits = u32::from(base);
    let mask = if prefix == 0 { 0 } else { u32::MAX << (32 - prefix) };
    let network = base_bits & mask;
    let host_count = 1u32 << (32 - prefix);

    (0..host_count).map(|i| Ipv4Addr::from(network + i)).collect()
}

fn probe(ip: Ipv4Addr, port: u16, timeout_ms: u64) -> Option<Duration> {
    let addr = format!("{}:{}", ip, port);
    let start = Instant::now();
    let sock_addr = addr.parse().ok()?;
    match TcpStream::connect_timeout(&sock_addr, Duration::from_millis(timeout_ms)) {
        Ok(_) => Some(start.elapsed()),
        Err(_) => None,
    }
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("usage: multiping <cidr> [port] [timeout-ms]");
        std::process::exit(1);
    }

    let cidr = &args[1];
    let port: u16 = args.get(2).map(|s| s.parse().unwrap_or(443)).unwrap_or(443);
    let timeout_ms: u64 = args.get(3).map(|s| s.parse().unwrap_or(500)).unwrap_or(500);

    let hosts = expand_cidr(cidr);
    let mut handles = Vec::new();

    for ip in hosts {
        handles.push(thread::spawn(move || {
            probe(ip, port, timeout_ms).map(|d| (ip, d))
        }));
    }

    let mut results: Vec<(Ipv4Addr, Duration)> = handles
        .into_iter()
        .filter_map(|h| h.join().ok().flatten())
        .collect();

    results.sort_by_key(|(_, d)| *d);

    for (ip, d) in &results {
        println!("{} up, {:.1} ms", ip, d.as_secs_f64() * 1000.0);
    }
    println!("{} of {} hosts responded on port {}", results.len(), expand_cidr(cidr).len(), port);
}
