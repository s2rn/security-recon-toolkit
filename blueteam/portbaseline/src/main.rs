use std::collections::HashSet;
use std::env;
use std::fs;
use std::net::{TcpStream, ToSocketAddrs};
use std::time::Duration;

fn scan(host: &str, ports: &[u16]) -> HashSet<u16> {
    let mut open = HashSet::new();
    for &port in ports {
        let addr = format!("{}:{}", host, port);
        if let Ok(mut addrs) = addr.to_socket_addrs() {
            if let Some(sock_addr) = addrs.next() {
                if TcpStream::connect_timeout(&sock_addr, Duration::from_millis(300)).is_ok() {
                    open.insert(port);
                }
            }
        }
    }
    open
}

fn parse_ports(spec: &str) -> Vec<u16> {
    let mut out = Vec::new();
    for part in spec.split(',') {
        if let Some((a, b)) = part.split_once('-') {
            if let (Ok(lo), Ok(hi)) = (a.parse::<u16>(), b.parse::<u16>()) {
                for p in lo..=hi {
                    out.push(p);
                }
            }
        } else if let Ok(p) = part.parse::<u16>() {
            out.push(p);
        }
    }
    out
}

fn load_baseline(path: &str) -> HashSet<u16> {
    fs::read_to_string(path)
        .unwrap_or_default()
        .lines()
        .filter_map(|l| l.trim().parse::<u16>().ok())
        .collect()
}

fn save_baseline(path: &str, ports: &HashSet<u16>) {
    let mut list: Vec<u16> = ports.iter().copied().collect();
    list.sort();
    let text = list.iter().map(|p| p.to_string()).collect::<Vec<_>>().join("\n");
    fs::write(path, text).expect("failed to write baseline");
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 4 {
        eprintln!("usage: portbaseline <host> <ports> <baseline|check> [baseline-file]");
        std::process::exit(1);
    }

    let host = &args[1];
    let ports = parse_ports(&args[2]);
    let mode = &args[3];
    let baseline_path = args.get(4).map(|s| s.as_str()).unwrap_or("baseline-ports.txt");

    let current = scan(host, &ports);

    if mode == "baseline" {
        save_baseline(baseline_path, &current);
        println!("baseline written: {} open ports", current.len());
        return;
    }

    let old = load_baseline(baseline_path);
    for p in old.difference(&current) {
        println!("closed since baseline: {}", p);
    }
    for p in current.difference(&old) {
        println!("newly open since baseline: {}", p);
    }
}
