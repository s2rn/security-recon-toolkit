use std::env;
use std::net::TcpStream;
use std::time::Duration;

fn probe(host: &str, port: u16, size: usize) -> bool {
    let addr = format!("{}:{}", host, port);
    let payload = vec![0x41u8; size];
    match TcpStream::connect_timeout(&addr.parse().unwrap_or_else(|_| {
        use std::net::ToSocketAddrs;
        addr.to_socket_addrs().unwrap().next().unwrap()
    }), Duration::from_secs(3)) {
        Ok(mut stream) => {
            use std::io::Write;
            stream.set_write_timeout(Some(Duration::from_secs(2))).ok();
            stream.write_all(&payload).is_ok()
        }
        Err(_) => false,
    }
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 3 {
        eprintln!("usage: mtudiscover <host> <port>");
        eprintln!("sends increasingly large single writes to approximate the practical payload ceiling for the path");
        std::process::exit(1);
    }

    let host = &args[1];
    let port: u16 = args[2].parse().expect("invalid port");

    let sizes = [64, 128, 256, 512, 576, 1024, 1400, 1460, 1500, 4096, 8192, 16384, 65000];
    let mut last_ok = 0;
    for &size in &sizes {
        let ok = probe(host, port, size);
        println!("payload {:>6} bytes: {}", size, if ok { "accepted" } else { "failed" });
        if ok {
            last_ok = size;
        } else {
            break;
        }
    }
    println!("largest accepted single write: {} bytes", last_ok);
}
