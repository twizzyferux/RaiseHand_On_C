# -*- coding: utf-8 -*-
"""Put the Discord bot and app downloads on the VPS. Password from RH_ROOT_PASS."""
import os
import sys
from pathlib import Path

import paramiko

ROOT = Path(r"D:/school_messenger_plain")
HOST = "79.182.59.238"
PASSWORD = os.environ.get("RH_ROOT_PASS", "")

FILES = [
    (ROOT / "discord_bot" / "bot.py", "/opt/raisehand/discord_bot/bot.py"),
    (ROOT / "discord_bot" / "report_bridge.py", "/opt/raisehand/discord_bot/report_bridge.py"),
    (ROOT / "discord_bot" / "monitor.py", "/opt/raisehand/discord_bot/monitor.py"),
    (
        ROOT / "raisehand_pc" / "build" / "app" / "Release" / "RaiseHandPC.exe",
        "/opt/raisehand/raisehand_pc/build/app/Release/RaiseHandPC.exe",
    ),
    (
        ROOT / "raisehand_qt" / "build-android" / "RaiseHand.apk",
        "/opt/raisehand/raisehand_qt/build-android/RaiseHand.apk",
    ),
]

REMOTE = r"""
set -euo pipefail
mkdir -p /opt/raisehand/discord_bot \
  /opt/raisehand/raisehand_pc/build/app/Release \
  /opt/raisehand/raisehand_qt/build-android
/opt/raisehand/.venv/bin/pip install -q "discord.py==2.3.2" aiohttp
chown -R raisehand:raisehand /opt/raisehand/discord_bot /opt/raisehand/raisehand_pc /opt/raisehand/raisehand_qt
cat > /etc/systemd/system/raisehand-bot.service <<'UNIT'
[Unit]
Description=RaiseHand Discord bot
After=network.target raisehand.service

[Service]
WorkingDirectory=/opt/raisehand
EnvironmentFile=/etc/raisehand.env
ExecStart=/opt/raisehand/.venv/bin/python discord_bot/bot.py
Restart=on-failure
User=raisehand
Group=raisehand
NoNewPrivileges=true

[Install]
WantedBy=multi-user.target
UNIT
systemctl daemon-reload
systemctl enable --now raisehand-bot
sleep 3
systemctl is-active raisehand-bot
journalctl -u raisehand-bot -n 20 --no-pager
echo
ls -lh /opt/raisehand/raisehand_pc/build/app/Release/RaiseHandPC.exe /opt/raisehand/raisehand_qt/build-android/RaiseHand.apk
"""


def main() -> int:
    if not PASSWORD:
        print("no password", file=sys.stderr)
        return 1
    client = paramiko.SSHClient()
    client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    client.connect(HOST, username="root", password=PASSWORD, timeout=20)
    sftp = client.open_sftp()

    def ensure(path: str) -> None:
        parts = path.strip("/").split("/")[:-1]
        cur = ""
        for part in parts:
            cur += "/" + part
            try:
                sftp.stat(cur)
            except FileNotFoundError:
                sftp.mkdir(cur)

    for src, dest in FILES:
        ensure(dest)
        print("put", src.name, src.stat().st_size)
        sftp.put(str(src), dest)
    sftp.close()
    _stdin, stdout, stderr = client.exec_command(REMOTE, timeout=300)
    print(stdout.read().decode("utf-8", "replace"))
    err = stderr.read().decode("utf-8", "replace")
    if err:
        print(err[-2000:])
    code = stdout.channel.recv_exit_status()
    print("exit", code)
    client.close()
    return code


if __name__ == "__main__":
    raise SystemExit(main())
