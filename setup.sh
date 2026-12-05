#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
if ! command -v docker >/dev/null && [[ "$(uname -s)" == Darwin ]] && command -v brew >/dev/null; then
    brew install --cask docker-desktop
fi
if ! docker info >/dev/null 2>&1; then
    if [[ "$(uname -s)" == Darwin && -d /Applications/Docker.app ]]; then
        open -a Docker
        for i in {1..60}; do docker info >/dev/null 2>&1 && break; sleep 2; done
    fi
    docker info >/dev/null || { echo "Uruchom Docker Engine lub Docker Desktop i powtórz instalację."; exit 1; }
fi
python3 -c 'import sys; sys.exit(sys.version_info < (3, 11))' || { echo "Wymagany Python 3.11+."; exit 1; }
python3 -m venv .venv
.venv/bin/python -m ensurepip --upgrade
.venv/bin/python -m pip install -r server/requirements.txt
npm ci
npm run build
docker build --platform linux/amd64 -t qt-lab-compiler:6.8.3 compiler
.venv/bin/python -m server.check_compiler
echo 'Instalacja zakończona. Uruchom npm start.'
