#!/bin/bash
set -eo pipefail
cd "$(dirname "$0")"
chmod +x ld.lld
. ./env.sh
cd source
cargo build --locked --release -j3 --target aarch64-unknown-linux-musl --features sqlite
