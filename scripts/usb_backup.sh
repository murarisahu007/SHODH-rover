#!/usr/bin/env bash
# Saves running Pi 5 rover code, models, datasets, and systemd units to the largest USB partition
set -e
USB_PART=$(lsblk -b -rn -o NAME,TYPE,SIZE | awk '$1 ~ /^sd[a-z][0-9]+$/ && $2=="part" {print $3, "/dev/"$1}' | sort -nr | head -n1 | awk '{print $2}')
if [ -z "$USB_PART" ]; then
  echo "ERROR: No USB drive detected."
  exit 1
fi

echo "Using largest USB partition: $USB_PART"
sudo umount "$USB_PART" 2>/dev/null || true
USB_MNT="/mnt/shodh_usb"
sudo mkdir -p "$USB_MNT"
sudo mount -o rw,uid=$(id -u),gid=$(id -g),umask=000 "$USB_PART" "$USB_MNT" 2>/dev/null || sudo mount -o rw "$USB_PART" "$USB_MNT"

DEST="$USB_MNT/SHODH_PI5_BACKUP_$(date +%Y%m%d_%H%M%S)"
sudo mkdir -p "$DEST/systemd"

[ -f ~/rover.py ] && sudo cp -v ~/rover.py "$DEST/"
[ -d ~/models ] && sudo cp -rv ~/models "$DEST/"
[ -d ~/shodh_dataset ] && sudo cp -rv ~/shodh_dataset "$DEST/"
sudo cp -v /etc/systemd/system/rover*.service "$DEST/systemd/" 2>/dev/null || true
pip3 freeze | sudo tee "$DEST/requirements_frozen.txt" > /dev/null

sync
sudo umount "$USB_MNT"
echo "DONE! Backup saved to $DEST and USB safely unmounted."
