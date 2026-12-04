# Calibration & Troubleshooting Guide

## 1. Camera-to-Rover Distance Alignment (`NOSE_Y = 404.0`)
In `raspberry_pi/rover.py`:
- `SRC = ((0.14, 0.36), (0.86, 0.36), (0.99, 0.98), (0.01, 0.98))`
- `DST = ((0.10, 0.06), (0.90, 0.06), (0.96, 0.84), (0.04, 0.84))`
- If your camera is mounted higher or tilted steeper, adjust `SRC` top row `0.36` up/down by `±0.04` until straight floor tiles appear parallel in `2D NEON MAP` mode.

## 2. Adjusting Object Safety Clearance Field
- `SAFE_RAD = 16.0` (on `240×240` grid = **`32 px`** safety halo on the `480×480` display).
- `TIGHT_RAD = 10.0` (`20 px` fallback for tight doorways).
- Increase `SAFE_RAD` to `18.0` for wider chassis builds, or reduce to `14.0` for compact corridors.

## 3. Common Issues & Fixes
| Symptom | Likely Cause | Fix |
| :--- | :--- | :--- |
| **`NO ARDUINO` in dashboard** | Missing `dialout` permission or bad USB cable | Run `sudo usermod -aG dialout $USER && sudo reboot` and use a data-capable USB-B cable. |
| **Wheels buzz but do not move** | Low battery voltage or L298N voltage drop (`~1.8V`) | Recharge 3S LiPo (`> 11.1V`) and keep speed slider `>= 65%`. |
| **Rover spins in place when moving forward** | One motor bank wired reversed | Swap `OUT1`/`OUT2` or `OUT3`/`OUT4` on the L298N. |
| **Pi 5 reboots when arm moves** | Shared `5V` rail causing brownout | Move PCA9685 `V+` to Buck #2 (`5V/3A`) and keep Buck #1 (`5.1V/5A`) exclusively on Pi 5. |
| **`NO_CAM` in HUD** | Camera busy or disconnected | Run `sudo fuser -k /dev/video0 && sudo systemctl restart rover.service`. |
