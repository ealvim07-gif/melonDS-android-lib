set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
sed -E 's/@SLIRP_MAJOR_VERSION@/4/g;s/@SLIRP_MINOR_VERSION@/8/g;s/@SLIRP_MICRO_VERSION@/0/g;s/@SLIRP_VERSION_STRING@/"4.8.0"/g' src/libslirp-version.h.in >"$out/libslirp-version.h"
gcc -O1 -DG_LOG_DOMAIN='"slirp"' -DMELONDS_CGEAR_LOCAL -ffunction-sections -fdata-sections -Wl,--gc-sections -Iglib -Isrc -I"$out" src/socket.c test/cgear.c -o "$out/route"
"$out/route"
