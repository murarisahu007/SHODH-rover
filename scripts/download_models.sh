#!/usr/bin/env bash
set -e
mkdir -p "$HOME/models"
echo "Downloading MobileNet-SSD prototxt..."
curl -fsSL -o "$HOME/models/MobileNetSSD_deploy.prototxt"   https://raw.githubusercontent.com/chuanqi305/MobileNet-SSD/master/voc/MobileNetSSD_deploy.prototxt || curl -fsSL -o "$HOME/models/MobileNetSSD_deploy.prototxt"   https://raw.githubusercontent.com/djmv/MobilNet_SSD_opencv/master/MobileNetSSD_deploy.prototxt

echo "Downloading MobileNet-SSD caffemodel (~23 MB)..."
curl -fsSL -o "$HOME/models/MobileNetSSD_deploy.caffemodel"   https://huggingface.co/spaces/Imran606/cds/resolve/main/MobileNetSSD_deploy.caffemodel || curl -fsSL -o "$HOME/models/MobileNetSSD_deploy.caffemodel"   https://raw.githubusercontent.com/djmv/MobilNet_SSD_opencv/master/MobileNetSSD_deploy.caffemodel

ls -lh "$HOME/models/"
echo "DONE! MobileNet-SSD weights installed in ~/models/."
