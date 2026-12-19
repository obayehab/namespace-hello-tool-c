#!/usr/bin/env bash
set -euo pipefail

if ! command -v apt-get >/dev/null 2>&1; then
    echo "This helper currently supports Ubuntu/Debian systems using apt."
    exit 1
fi

if [[ "${EUID}" -eq 0 ]]; then
    SUDO=""
else
    SUDO="sudo"
fi

echo "Installing the C build tools..."
${SUDO} apt-get update
${SUDO} apt-get install -y build-essential

echo
echo "Setup complete. Build the project with: make"
echo "Run it with: sudo ./nstool"
