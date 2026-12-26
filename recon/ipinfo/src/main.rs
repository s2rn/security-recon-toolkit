use std::env;
use std::net::Ipv4Addr;

fn classify(ip: Ipv4Addr) -> Vec<&'static str> {
    let mut tags = Vec::new();
    let o = ip.octets();

    if ip.is_loopback() {
        tags.push("loopback");
    }
    if ip.is_private() {
        tags.push("private (RFC1918)");
    }
    if ip.is_link_local() {
        tags.push("link-local");
    }
    if ip.is_multicast() {
        tags.push("multicast");
    }
    if ip.is_broadcast() {
        tags.push("broadcast");
    }
    if o[0] == 100 && (o[1] & 0xC0) == 64 {
        tags.push("carrier-grade NAT (RFC6598)");
    }
    if o[0] == 192 && o[1] == 0 && o[2] == 2 {
        tags.push("documentation (TEST-NET-1)");
    }
    if o[0] == 198 && o[1] == 51 && o[2] == 100 {
        tags.push("documentation (TEST-NET-2)");
    }
    if o[0] == 203 && o[1] == 0 && o[2] == 113 {
        tags.push("documentation (TEST-NET-3)");
    }
    if tags.is_empty() {
        tags.push("public/routable");
    }
    tags
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("usage: ipinfo <ipv4-address>");
        std::process::exit(1);
    }

    match args[1].parse::<Ipv4Addr>() {
        Ok(ip) => {
            println!("address: {}", ip);
            println!("binary: {:08b}.{:08b}.{:08b}.{:08b}", ip.octets()[0], ip.octets()[1], ip.octets()[2], ip.octets()[3]);
            for t in classify(ip) {
                println!("tag: {}", t);
            }
        }
        Err(e) => {
            eprintln!("invalid address: {}", e);
            std::process::exit(1);
        }
    }
}
