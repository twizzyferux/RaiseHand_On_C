# -*- coding: utf-8 -*-
"""Upload RaiseHand and install it on the VPS. Password comes from RH_ROOT_PASS."""
import os
import sys
import tarfile
import tempfile
from pathlib import Path

import paramiko

ROOT = Path(r"D:/school_messenger_plain")
HOST = "79.182.59.238"
PASSWORD = os.environ.get("RH_ROOT_PASS", "")

REMOTE = r"""
set -euo pipefail
export DEBIAN_FRONTEND=noninteractive
apt-get update -y
apt-get install -y python3-venv python3-pip nginx openssl
id raisehand >/dev/null 2>&1 || useradd --system --home /opt/raisehand --shell /usr/sbin/nologin raisehand
mkdir -p /opt/raisehand
tar -xzf /tmp/raisehand.tgz -C /opt/raisehand
python3 -m venv /opt/raisehand/.venv
/opt/raisehand/.venv/bin/pip install -q "SQLAlchemy>=2.0" "bcrypt>=4.0" "passlib>=1.7.4" "PyJWT>=2.8" python-dotenv
install -d -o raisehand -g raisehand /opt/raisehand/data /opt/raisehand/data/uploads
chown -R raisehand:raisehand /opt/raisehand
if [ ! -f /etc/raisehand.env ]; then
  secret=$(openssl rand -hex 32)
  printf 'RH_JWT_SECRET=%s\nRAISEHAND_HOST=127.0.0.1\nRAISEHAND_PORT=8787\n' "$secret" > /etc/raisehand.env
  chmod 600 /etc/raisehand.env
fi
cat > /etc/systemd/system/raisehand.service <<'UNIT'
[Unit]
Description=RaiseHand
After=network.target

[Service]
WorkingDirectory=/opt/raisehand
EnvironmentFile=/etc/raisehand.env
ExecStart=/opt/raisehand/.venv/bin/python -m server
Restart=on-failure
User=raisehand
Group=raisehand
NoNewPrivileges=true

[Install]
WantedBy=multi-user.target
UNIT
cat > /etc/nginx/sites-available/raisehand <<'NGINX'
server {
    listen 80 default_server;
    listen [::]:80 default_server;
    server_name _;
    client_max_body_size 12m;
    location / {
        proxy_pass http://127.0.0.1:8787;
        proxy_set_header Host $host;
        proxy_set_header X-Forwarded-For $remote_addr;
        proxy_set_header X-Forwarded-Proto $scheme;
    }
}
NGINX
ln -sfn /etc/nginx/sites-available/raisehand /etc/nginx/sites-enabled/raisehand
rm -f /etc/nginx/sites-enabled/default
nginx -t
systemctl daemon-reload
systemctl enable --now raisehand
systemctl reload nginx
ufw allow OpenSSH
ufw allow 80/tcp
ufw --force enable
sleep 1
curl -fsS http://127.0.0.1:8787/api/health
echo
systemctl is-active raisehand
"""


def build_tar(path: Path) -> None:
    include = ["server", "core", "web", "config"]
    with tarfile.open(path, "w:gz") as archive:
        for name in include:
            archive.add(ROOT / name, arcname=name, filter=skip)


def skip(info: tarfile.TarInfo):
    parts = set(Path(info.name).parts)
    if "__pycache__" in parts or info.name.endswith(".pyc"):
        return None
    return info


def main() -> int:
    if not PASSWORD:
        print("no password", file=sys.stderr)
        return 1
    with tempfile.TemporaryDirectory() as tmp:
        bundle = Path(tmp) / "raisehand.tgz"
        build_tar(bundle)
        client = paramiko.SSHClient()
        client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        client.connect(HOST, username="root", password=PASSWORD, timeout=20)
        sftp = client.open_sftp()
        sftp.put(str(bundle), "/tmp/raisehand.tgz")
        sftp.close()
        _stdin, stdout, stderr = client.exec_command(REMOTE, timeout=600)
        out = stdout.read().decode("utf-8", "replace")
        err = stderr.read().decode("utf-8", "replace")
        code = stdout.channel.recv_exit_status()
        print(out)
        print(err)
        print("exit", code)
        client.close()
        return code


if __name__ == "__main__":
    raise SystemExit(main())
