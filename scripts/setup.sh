#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
mkdir -p "$root/bin"
cd "$root"
for d in recon/* web/* network/* crypto/* reporting/*; do
	if [ -f "$d/main.go" ]; then
		name=$(basename "$d")
		go build -o "bin/$name" "./$d"
	fi
done
gcc -O2 -Wall -o "$root/bin/sockcheck" "$root/c/sockcheck/sockcheck.c"
g++ -O2 -Wall -std=c++17 -pthread -o "$root/bin/portsweep" "$root/cpp/portsweep/portsweep.cpp"
rustc --edition 2021 -O "$root/rust/entropycalc/src/main.rs" -o "$root/bin/entropycalc"
nasm -f elf64 "$root/asm/xorstream.asm" -o /tmp/xorstream.o
ld /tmp/xorstream.o -o "$root/bin/xorstream"
javac -d "$root/bin" "$root/java/headerprobe/HeaderProbe.java"
