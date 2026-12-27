use std::env;

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("usage: bucketgen <keyword> [extra-keyword...]");
        std::process::exit(1);
    }

    let suffixes = [
        "", "-backup", "-backups", "-dev", "-staging", "-prod", "-production",
        "-assets", "-static", "-media", "-logs", "-data", "-files", "-uploads",
        "-archive", "-internal", "-public", "-private", "-test", "-old",
    ];

    let keywords = &args[1..];
    let mut seen = std::collections::HashSet::new();

    for keyword in keywords {
        let base = keyword.to_lowercase().replace(' ', "-");
        for suffix in suffixes.iter() {
            let name = format!("{}{}", base, suffix);
            if seen.insert(name.clone()) {
                println!("{}", name);
            }
        }
    }
}
