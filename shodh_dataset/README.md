# SHODH Dataset & Model Weights (`shodh_dataset/`)

This folder holds the YOLO/ONNX training schema (`data.yaml`, `classes.txt`), pretrained model downloader (`fetch_public_datasets.py`), and custom model trainer (`train_shodh.py`). No dummy/placeholder images are tracked in Git.

## 1. Download Active Pretrained Model (`MobileNet-SSD`)
```bash
python3 shodh_dataset/fetch_public_datasets.py
```

## 2. Capture Real Rover Camera Frames
On your Raspberry Pi 5:
```bash
python3 scripts/collect_dataset.py
```
Press **SPACE** to capture individual `640×480` frames or **A** to auto-capture every `1 s` into `images/train/`, then annotate with [Roboflow](https://roboflow.com/) or [LabelImg](https://github.com/HumanSignal/labelImg).

## 3. Public Benchmark Datasets for Expanding Training
- **PASCAL VOC 2007 & 2012:** http://host.robots.ox.ac.uk/pascal/VOC/
- **RDD2022 Road Damage & Potholes:** https://github.com/sekilab/RoadDamageDetector
- **Kaggle Pothole Detection:** https://www.kaggle.com/datasets/atulyakumar98/pothole-detection-dataset
- **NASA JPL AI4Mars Terrain:** https://github.com/nasa-jpl/AI4Mars
- **SUN RGB-D Indoor Obstacles:** https://rgbd.cs.princeton.edu/
- **MS COCO 2017:** https://cocodataset.org/

## 4. Train & Export Custom ONNX for Raspberry Pi 5
```bash
pip install ultralytics
python3 shodh_dataset/train_shodh.py
```
