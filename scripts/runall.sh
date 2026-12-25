#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
target="${1:?target host required}"
"$root/bin/portscan" -host "$target" -ports 1-1024
"$root/bin/bannergrab" -host "$target" -port 80
"$root/bin/headercheck" -url "https://$target"
"$root/bin/robotscheck" -url "https://$target"
