#!/usr/bin/env python3
"""
SHODH Dataset & Model Fetcher
Downloads pretrained MobileNet-SSD weights for Raspberry Pi 5 inference
and prints benchmark dataset URLs for expanding training.
"""
import os
import urllib.request

BASE = os.path.dirname(os.path.abspath(__file__))
MODELS_DIR = os.path.join(os.path.expanduser("~"), "models")
os.makedirs(MODELS_DIR, exist_ok=True)

WEIGHTS = {
    "MobileNetSSD_deploy.prototxt": [
        "https://raw.githubusercontent.com/chuanqi305/MobileNet-SSD/master/voc/MobileNetSSD_deploy.prototxt",
        "https://raw.githubusercontent.com/djmv/MobilNet_SSD_opencv/master/MobileNetSSD_deploy.prototxt",
    ],
    "MobileNetSSD_deploy.caffemodel": [
        "https://huggingface.co/spaces/Imran606/cds/resolve/main/MobileNetSSD_deploy.caffemodel",
        "https://raw.githubusercontent.com/djmv/MobilNet_SSD_opencv/master/MobileNetSSD_deploy.caffemodel",
    ],
}

def download_weights():
    for fname, urls in WEIGHTS.items():
        dst = os.path.join(MODELS_DIR, fname)
        if os.path.isfile(dst) and os.path.getsize(dst) > 1000:
            print(f"[OK] Already exists: {dst}")
            continue
        for url in urls:
            try:
                print(f"[DL] Fetching {fname} from {url} ...")
                urllib.request.urlretrieve(url, dst)
                if os.path.getsize(dst) > 1000:
                    print(f"[OK] Saved {dst} ({os.path.getsize(dst)} bytes)")
                    break
            except Exception as e:
                print(f"[WARN] Failed {url}: {e}")

if __name__ == "__main__":
    download_weights()
    print("\nDataset ready in:", BASE)
    print("Benchmark Sources to Expand Training:")
    print("  - Pothole Detection : https://github.com/sekilab/RoadDamageDetector")
    print("  - AI4Mars Terrain   : https://github.com/nasa-jpl/AI4Mars")
    print("  - PASCAL VOC        : http://host.robots.ox.ac.uk/pascal/VOC/")
