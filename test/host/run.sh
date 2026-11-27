#!/bin/sh
# Host tests for lib/core: plain assert programs built with the system c++.
set -eu
root=$(cd "$(dirname "$0")/../.." && pwd)
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
for t in "$root"/test/host/test_*.cpp; do
    name=$(basename "$t" .cpp)
    c++ -std=c++17 -Wall -Wextra -Werror -UNDEBUG -I"$root/lib/core" \
        "$t" "$root"/lib/core/*.cpp -o "$out/$name"
    "$out/$name"
done
