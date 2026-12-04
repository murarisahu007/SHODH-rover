# Contributing to SHODH

Contributions improving vision accuracy, custom YOLO weights, ROS 2 bridges, or chassis CAD models are welcome!

## Workflow
1. Fork the repository and create a feature branch: `git checkout -b feat/your-feature`
2. Test Python syntax (`python3 -m py_compile raspberry_pi/rover.py`) and verify hardware safety limits (`< 22 cm` ultrasonic cutoff, `EMERGENCY KILLSWITCH`).
3. Commit with clear messages (`feat:`, `fix:`, `docs:`) and open a Pull Request using the PR template.
