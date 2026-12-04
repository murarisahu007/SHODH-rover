"""
SHODH — Raspberry Pi 5 USB Camera & MobileNet-SSD Quick Diagnostic
Run: python3 raspberry_pi/camera_calibration_test.py
"""
import os
import time
import cv2

def main():
    print("=== 1. Checking USB Cameras (/dev/video0..5) ===")
    found = None
    for i in range(6):
        cap = cv2.VideoCapture(i, cv2.CAP_V4L2)
        if not cap.isOpened():
            cap = cv2.VideoCapture(i)
        if cap.isOpened():
            cap.set(cv2.CAP_PROP_FOURCC, cv2.VideoWriter_fourcc(*"MJPG"))
            cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
            cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)
            t0 = time.perf_counter()
            ok, frame = cap.read()
            dt = (time.perf_counter() - t0) * 1000.0
            if ok and frame is not None and frame.size > 0:
                print(f"[OK] Camera index {i}: shape={frame.shape}, capture={dt:.1f} ms")
                found = i
                cap.release()
                break
            cap.release()
    if found is None:
        print("[FAIL] No USB camera detected. Check USB port and 'video' group permissions.")

    print("\n=== 2. Checking MobileNet-SSD Model Weights ===")
    mdir = os.path.expanduser("~/models")
    proto = os.path.join(mdir, "MobileNetSSD_deploy.prototxt")
    model = os.path.join(mdir, "MobileNetSSD_deploy.caffemodel")
    if os.path.isfile(proto) and os.path.isfile(model) and os.path.getsize(model) > 1_000_000:
        net = cv2.dnn.readNetFromCaffe(proto, model)
        print(f"[OK] Loaded MobileNet-SSD ({os.path.getsize(model)/1e6:.2f} MB) successfully.")
    else:
        print("[WARN] Model files missing in ~/models/. Run: bash scripts/download_models.sh")

if __name__ == "__main__":
    main()
