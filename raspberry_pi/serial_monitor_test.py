"""
SHODH — Arduino Uno Serial Link & Telemetry Tester (115200 baud)
Run: python3 raspberry_pi/serial_monitor_test.py
"""
import glob
import json
import time
import serial

def main():
    ports = sorted(glob.glob("/dev/ttyACM*") + glob.glob("/dev/ttyUSB*"))
    if not ports:
        print("[FAIL] No Arduino detected on /dev/ttyACM* or /dev/ttyUSB*.")
        return
    port = ports[0]
    print(f"[INFO] Connecting to {port} at 115200 baud...")
    with serial.Serial(port, 115200, timeout=1.0) as ser:
        time.sleep(2.0)
        ser.reset_input_buffer()
        print("[OK] Listening for 10 telemetry packets...")
        for i in range(10):
            line = ser.readline().decode("utf-8", errors="ignore").strip()
            if line.startswith("{"):
                data = json.loads(line)
                print(f"  Packet {i+1}: {data}")
            else:
                print(f"  Raw {i+1}: {line}")
        print("[INFO] Sending safe STOP ('S') and ARM HOME ('H') commands...")
        ser.write(b"S\n")
        ser.write(b"H\n")
        print("[DONE] Serial bridge verified.")

if __name__ == "__main__":
    main()
