#!/bin/sh
# SPDX-License-Identifier: Apache-2.0
set -eu
here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
sdk=$(CDPATH= cd -- "${1:-$here/../..}" && pwd)
(cd "$sdk" && sha256sum -c -) <<'PINS'
9b62198cc31093ef4de54ba91a010dd3118f00faf936550bce164af878f8e45e  sen5x_i2c.h
76a6211089ac94f9b5f54f401f8e329fae2a25c5d8e5eb079c4abad75cfc4dbd  sensirion_config.h
PINS
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

cc -std=c11 -Wall -Wextra -Werror -I"$tmp" -isystem "$sdk" "$here/test.c" -o "$tmp/check"
"$tmp/check"
echo "PASS SEN5X synthetic host checks"
