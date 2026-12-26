use std::env;
use std::net::UdpSocket;

fn parse_mac(mac: &str) -> Option<[u8; 6]> {
    let parts: Vec<&str> = mac.split(|c| c == ':' || c == '-').collect();
    if parts.len() != 6 {
        return None;
    }
    let mut out = [0u8; 6];
    for (i, p) in parts.iter().enumerate() {
        out[i] = u8::from_str_radix(p, 16).ok()?;
    }
    Some(out)
}

fn build_packet(mac: [u8; 6]) -> Vec<u8> {
    let mut packet = vec![0xFFu8; 6];
    for _ in 0..16 {
        packet.extend_from_slice(&mac);
    }
    packet
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("usage: wolsend <mac-address> [broadcast-ip:port]");
        std::process::exit(1);
    }

    let mac = match parse_mac(&args[1]) {
        Some(m) => m,
        None => {
            eprintln!("invalid MAC address");
            std::process::exit(1);
        }
    };

    let target = args.get(2).map(|s| s.as_str()).unwrap_or("255.255.255.255:9");
    let packet = build_packet(mac);

    let socket = UdpSocket::bind("0.0.0.0:0").expect("bind failed");
    socket.set_broadcast(true).expect("set_broadcast failed");
    match socket.send_to(&packet, target) {
        Ok(n) => println!("sent {} bytes to {}", n, target),
        Err(e) => {
            eprintln!("send failed: {}", e);
            std::process::exit(1);
        }
    }
}
