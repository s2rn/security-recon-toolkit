use std::collections::HashMap;
use std::env;
use std::fs;
use std::io::{Read, Write};
use std::net::TcpStream;
use std::time::Duration;

fn grab_banner(host: &str, port: u16) -> Option<String> {
    let addr = format!("{}:{}", host, port);
    let mut stream = TcpStream::connect_timeout(&addr.parse().ok()?, Duration::from_secs(3)).ok()?;
    stream.set_read_timeout(Some(Duration::from_secs(2))).ok()?;
    let _ = stream.write_all(b"\r\n");
    let mut buf = [0u8; 256];
    let n = stream.read(&mut buf).unwrap_or(0);
    Some(String::from_utf8_lossy(&buf[..n]).trim().to_string())
}

fn load_snapshot(path: &str) -> HashMap<String, String> {
    fs::read_to_string(path)
        .unwrap_or_default()
        .lines()
        .filter_map(|l| l.split_once('\t'))
        .map(|(k, v)| (k.to_string(), v.to_string()))
        .collect()
}

fn save_snapshot(path: &str, data: &HashMap<String, String>) {
    let mut lines: Vec<String> = data.iter().map(|(k, v)| format!("{}\t{}", k, v)).collect();
    lines.sort();
    fs::write(path, lines.join("\n")).expect("write failed");
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 4 {
        eprintln!("usage: bannerdiff <host:port,host:port,...> <snapshot|check> <snapshot-file>");
        std::process::exit(1);
    }

    let targets: Vec<&str> = args[1].split(',').collect();
    let mode = &args[2];
    let snapshot_path = &args[3];

    let mut current = HashMap::new();
    for target in &targets {
        if let Some((host, port_str)) = target.rsplit_once(':') {
            if let Ok(port) = port_str.parse::<u16>() {
                let banner = grab_banner(host, port).unwrap_or_else(|| "(no response)".to_string());
                current.insert(target.to_string(), banner);
            }
        }
    }

    if mode == "snapshot" {
        save_snapshot(snapshot_path, &current);
        println!("snapshot saved for {} target(s)", current.len());
        return;
    }

    let old = load_snapshot(snapshot_path);
    for (target, banner) in &current {
        match old.get(target) {
            Some(prev) if prev != banner => {
                println!("CHANGED {}: \"{}\" -> \"{}\"", target, prev, banner);
            }
            None => {
                println!("NEW {}: \"{}\"", target, banner);
            }
            _ => {}
        }
    }
    for target in old.keys() {
        if !current.contains_key(target) {
            println!("MISSING {} (was: \"{}\")", target, old[target]);
        }
    }
}
