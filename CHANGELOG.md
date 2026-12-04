# Changelog

## [v1.0.0] - 2026-12-04
### Added
- Calibrated ground homography aligning camera bottom edge directly with rover nose (`NOSE_Y = 404.0`).
- Visible translucent `32 px` safety clearance fields (`SAFE_RAD = 16.0`) around every obstacle and pothole with `20 px` tight-corridor fallback.
- Hybrid MobileNet-SSD + `5×5` median CIE LAB + Sobel edge-texture obstacle fusion.
- Anti-flicker `60×60` nose-to-pin A* planner with `0.40` path-continuity hysteresis and `0.85` high-torque skid-pivot pulses.
- Dual-mode Neon AI Mission Control web dashboard (`frontend/index.html`) for Vercel with Live Rover connector and 60 FPS Demo Simulator.
- Complete Arduino Uno R3 firmware (`rover_uno.ino`) + hardware assembly diagnostic sketch.
- GitHub Actions CI pipeline and headless Raspberry Pi 5 `systemd` boot automation.
