#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
target="${1:?target host required}"
"$root/bin/portscan" -host "$target" -ports 1-1024
"$root/bin/sockcheck" "$target" 443
"$root/bin/bannergrab" -host "$target" -port 80
"$root/bin/headercheck" -url "https://$target"
"$root/bin/robotscheck" -url "https://$target"
perl "$root/perl/httphead/httphead.pl" "$target" 80 /
lua5.4 "$root/lua/mutate/mutate.lua" "$root/wordlists/common-usernames.txt" | head -5
