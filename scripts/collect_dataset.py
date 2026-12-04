import os
import time
import cv2

SAVE_DIR = os.path.expanduser("~/shodh_dataset/images/train")
os.makedirs(SAVE_DIR, exist_ok=True)

cap = cv2.VideoCapture(0, cv2.CAP_V4L2)
if not cap.isOpened():
    cap = cv2.VideoCapture(0)
cap.set(cv2.CAP_PROP_FOURCC, cv2.VideoWriter_fourcc(*"MJPG"))
cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

auto_save, last_t, count = False, 0.0, len(os.listdir(SAVE_DIR))
print("Controls: [SPACE] Save Frame | [A] Toggle Auto-Save (1s) | [Q] Quit")

while True:
    ok, frame = cap.read()
    if not ok:
        continue
    now = time.monotonic()
    if auto_save and (now - last_t) >= 1.0:
        last_t = now
        fname = os.path.join(SAVE_DIR, f"shodh_{int(time.time() * 1000)}.jpg")
        cv2.imwrite(fname, frame)
        count += 1
        print(f"Saved {fname} (Total: {count})")

    vis = frame.copy()
    cv2.putText(
        vis, f"Saved: {count} | Auto: {'ON' if auto_save else 'OFF'}",
        (12, 28), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 255, 160), 2
    )
    cv2.imshow("SHODH Dataset Collector", vis)
    key = cv2.waitKey(1) & 0xFF
    if key == ord(" "):
        fname = os.path.join(SAVE_DIR, f"shodh_{int(time.time() * 1000)}.jpg")
        cv2.imwrite(fname, frame)
        count += 1
        print(f"Saved {fname} (Total: {count})")
    elif key == ord("a"):
        auto_save = not auto_save
    elif key == ord("q"):
        break

cap.release()
cv2.destroyAllWindows()
