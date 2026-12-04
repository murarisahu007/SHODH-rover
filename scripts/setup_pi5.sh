#!/usr/bin/env bash
set -e
echo "=== SHODH Raspberry Pi 5 Automated Setup ==="
REPO_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

sudo apt-get update
sudo apt-get install -y python3-pip python3-opencv curl psmisc

pip3 install --break-system-packages -r "$REPO_DIR/requirements.txt"

cp -v "$REPO_DIR/raspberry_pi/rover.py" "$HOME/rover.py"
bash "$REPO_DIR/scripts/download_models.sh"

python3 -m py_compile "$HOME/rover.py"
sudo usermod -aG dialout,video "$USER"
sudo ufw allow 80/tcp 2>/dev/null || true
sudo ufw allow 5000/tcp 2>/dev/null || true

sudo tee /etc/systemd/system/rover.service > /dev/null << EOF
[Unit]
Description=SHODH Neon AI Calibrated Rover Boot Service
After=network-online.target
Wants=network-online.target

[Service]
Type=simple
User=$USER
WorkingDirectory=$HOME
Environment=PYTHONUNBUFFERED=1
AmbientCapabilities=CAP_NET_BIND_SERVICE
ExecStartPre=/bin/sleep 3
ExecStart=/usr/bin/python3 -u $HOME/rover.py
Restart=always
RestartSec=2

[Install]
WantedBy=multi-user.target
EOF

sudo systemctl daemon-reload
sudo systemctl enable rover.service
sudo systemctl restart rover.service
sleep 3
echo "BOOT ENABLED : $(systemctl is-enabled rover.service)"
echo "BOOT ACTIVE  : $(systemctl is-active rover.service)"
echo "DASHBOARD URL: http://$(hostname -I | awk '{print $1}')"
