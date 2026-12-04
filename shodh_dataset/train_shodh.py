#!/usr/bin/env python3
"""
Train custom SHODH YOLO detector and export ONNX for Raspberry Pi 5 OpenCV DNN.
Usage:
  pip install ultralytics
  python3 shodh_dataset/train_shodh.py
"""
import os
from ultralytics import YOLO

BASE = os.path.dirname(os.path.abspath(__file__))
DATA_YAML = os.path.join(BASE, "data.yaml")

def main():
    model = YOLO("yolo11n.pt")
    model.train(
        data=DATA_YAML,
        epochs=50,
        imgsz=320,
        batch=16,
        project=os.path.join(BASE, "runs"),
        name="shodh_detector",
    )
    best_pt = os.path.join(BASE, "runs", "shodh_detector", "weights", "best.pt")
    if os.path.isfile(best_pt):
        trained = YOLO(best_pt)
        trained.export(format="onnx", imgsz=320, simplify=True)
        print("Exported ONNX model ready for ~/models/shodh_custom.onnx")

if __name__ == "__main__":
    main()
