<p align="center">
  <img src="assets/images/shodh_hero_banner.png" alt="SHODH — Smart Habitat Observation & Data Harvester" width="100%" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-Raspberry%20Pi%205%20%2B%20Arduino%20Uno-00f0ff?style=for-the-badge" alt="Platform"/>
  <img src="https://img.shields.io/badge/Vision-MobileNet--SSD%20%2B%20CIE%20LAB%20%2B%20Sobel-ff2e88?style=for-the-badge" alt="Vision"/>
  <img src="https://img.shields.io/badge/Navigation-Anti--Flicker%20A*%20%2B%2032px%20Safe%20Field-00ff9d?style=for-the-badge" alt="Navigation"/>
  <img src="https://img.shields.io/badge/License-MIT-ffd000?style=for-the-badge" alt="License"/>
</p>

# SHODH — Smart Habitat Observation & Data Harvester

**SHODH** is an autonomous 4WD field-exploration and environmental-harvesting rover built on a **split-brain Raspberry Pi 5 + Arduino Uno R3** architecture. It fuses real-time **MobileNet-SSD** deep learning, **CIE LAB** pothole/floor-anomaly segmentation, and **Sobel edge-texture detection** onto a calibrated bird's-eye 2D map, plans collision-free **A\*** paths around **`32 px` safety clearance fields**, and streams live video and telemetry to a **Neon AI Mission Control** dashboard deployable on **Vercel**.

---

## Hardware Showcase & Cutaway

| Physical Rover Prototype | Internal Dual-Deck Blueprint |
| :---: | :---: |
| ![SHODH Rover Prototype](assets/images/shodh_rover_prototype.png) | ![SHODH Isometric Cutaway](assets/images/shodh_isometric_cutaway.png) |

---

## Key Capabilities

- **Calibrated True-Distance 2D Mapping:** Inverse Perspective Mapping (`H480` / `H240`) aligns the camera's near ground edge directly with the rover's front bumper (`NOSE_Y = 404.0`), eliminating forward visual offset.
- **Hybrid Multi-Cue Perception (`SSD-AI` + `LAB` + `Sobel`):** Detects 21 PASCAL VOC object classes, isolates dark negative drop-offs (`HOLE`), strips tile grout lines via `5×5` median filtering, and detects neutral grey obstacles via Sobel edge gradients.
- **`32 px` Safety Clearance Fields & Anti-Flicker A\*:** Renders translucent protective halos (`SAFE_RAD = 16 px` on the `240×240` grid) around every tracked hazard, plans 8-connected A\* routes with `0.40` path hysteresis, and automatically falls back to `20 px` clearance in narrow corridors.
- **Hard Real-Time Hardware Safety:** The Arduino Uno independently monitors a front `HC-SR04` ultrasonic sensor (`< 22 cm` instant PWM cutoff) and executes `0.85` high-torque zero-radius skid-pivots.
- **Environmental Harvesting & 4-DOF Manipulation:** Deploys a servo-actuated capacitive soil moisture probe (`A1`/`A2`), logs MQ hazardous gas telemetry (`A0`), and manipulates specimens with a PCA9685-driven 4-DOF wooden robotic arm.
- **Cloud Control + Built-In Simulator:** `frontend/index.html` connects live via Cloudflare HTTPS Tunnel (`?api=https://...`) and runs an interactive 60 FPS HTML5 simulator when hardware is offline.

---

## System Architecture

![SHODH Split-Brain System Architecture](assets/images/system_architecture.png)

---

## Calibrated 2D Neon AI HUD & Safety Clearance Fields

![SHODH Neon AI HUD Preview](assets/images/neon_ai_hud_preview.png)

---

## Circuit Wiring & Dual-Buck Power Isolation

![SHODH Circuit Wiring Diagram](assets/images/circuit_wiring_diagram.png)

See **[docs/CIRCUIT_CONNECTIONS.md](docs/CIRCUIT_CONNECTIONS.md)** for the complete pinout matrix and **[docs/HARDWARE_BOM_AND_ALTERNATIVES.md](docs/HARDWARE_BOM_AND_ALTERNATIVES.md)** for component selection and affordable alternatives.

---

## Repository Structure

```text
SHODH-smart-habitat-observation-and-data-harvester/
├── .github/                  # GitHub Actions CI + Issue/PR templates
├── arduino/
│   ├── rover_uno/            # Production Arduino Uno R3 firmware (.ino)
│   └── hardware_diagnostics/ # Bench test sketch for motors, sonars & servos
├── assets/images/            # Hero banner, rover visuals, circuit & architecture diagrams
├── docs/                     # Pinout guide, BOM, Serial/REST API spec, dataset sources
├── frontend/
│   └── index.html            # Vercel Neon AI Mission Control + Demo Simulator
├── raspberry_pi/
│   ├── rover.py              # Edge-AI vision, 2D map, A* planner & Flask server
│   ├── camera_calibration_test.py
│   ├── serial_monitor_test.py
│   └── models/               # MobileNet-SSD weight download instructions
├── scripts/
│   ├── setup_pi5.sh          # One-command Raspberry Pi 5 headless boot installer
│   ├── download_models.sh    # Downloads MobileNet-SSD .prototxt & .caffemodel
│   ├── collect_dataset.py    # Live USB camera frame harvester
│   └── usb_backup.sh         # Largest-partition USB backup utility
├── shodh_dataset/            # Real dataset config, public links & YOLO/ONNX trainer
├── systemd/                  # rover.service & rover-cloud.service auto-boot units
├── GITHUB_UPLOAD_GUIDE.md    # Step-by-step GitHub upgrade & Vercel publishing guide
├── requirements.txt          # Python dependencies
└── vercel.json               # Zero-config Vercel routing for frontend/index.html
```

---

## Quick Start

### 1. Flash Arduino Uno R3
1. Open `arduino/rover_uno/rover_uno.ino` in **Arduino IDE**.
2. Install **`Adafruit PWM Servo Driver Library`** via Library Manager.
3. Select **Board:** `Arduino Uno`, choose your COM port, and click **Upload**.

### 2. Deploy on Raspberry Pi 5 (Headless Auto-Boot)
```bash
git clone https://github.com/murarisahu007/SHODH-smart-habitat-observation-and-data-harvester.git
cd SHODH-smart-habitat-observation-and-data-harvester
chmod +x scripts/setup_pi5.sh
./scripts/setup_pi5.sh
```
Open `http://<YOUR_PI_IP>` in Chrome to access the live dashboard.

### 3. Deploy Frontend to Vercel
1. Import your GitHub repository at [vercel.com/new](https://vercel.com/new) with **Framework Preset:** `Other` and **Root Directory:** `./`.
2. Start a Cloudflare Tunnel on the Pi 5 (`cloudflared tunnel --url http://127.0.0.1:5000`), paste the `https://*.trycloudflare.com` URL into the top bar, and click **CONNECT LIVE**.

---

## License
Released under the [MIT License](LICENSE).
