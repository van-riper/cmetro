#!/bin/sh
# Builds the release version and installs it for the current user.
set -eu

cd "$(dirname "$0")"
make release
install -D -m 755 build/release/cmetro "$HOME/.local/bin/cmetro"
echo "Installed $HOME/.local/bin/cmetro"
