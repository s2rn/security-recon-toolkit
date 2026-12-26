use std::env;
use std::net::Ipv4Addr;

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("usage: subnetcalc <ip/prefix>");
        std::process::exit(1);
    }

    let parts: Vec<&str> = args[1].split('/').collect();
    if parts.len() != 2 {
        eprintln!("expected format a.b.c.d/nn");
        std::process::exit(1);
    }

    let ip: Ipv4Addr = parts[0].parse().expect("invalid ip");
    let prefix: u32 = parts[1].parse().expect("invalid prefix");
    if prefix > 32 {
        eprintln!("prefix must be 0-32");
        std::process::exit(1);
    }

    let ip_bits = u32::from(ip);
    let mask: u32 = if prefix == 0 { 0 } else { u32::MAX << (32 - prefix) };
    let network = ip_bits & mask;
    let broadcast = network | !mask;

    let usable_first = if prefix < 31 { network + 1 } else { network };
    let usable_last = if prefix < 31 { broadcast.saturating_sub(1) } else { broadcast };
    let total_hosts: u64 = 1u64 << (32 - prefix);
    let usable_hosts = if prefix < 31 { total_hosts.saturating_sub(2) } else { total_hosts };

    println!("network:    {}", Ipv4Addr::from(network));
    println!("broadcast:  {}", Ipv4Addr::from(broadcast));
    println!("netmask:    {}", Ipv4Addr::from(mask));
    println!("usable:     {} - {}", Ipv4Addr::from(usable_first), Ipv4Addr::from(usable_last));
    println!("host count: {}", usable_hosts);
}
