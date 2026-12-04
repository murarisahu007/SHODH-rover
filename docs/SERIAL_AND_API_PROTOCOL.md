# Serial & REST API Protocol Specification

## 1. Raspberry Pi 5 <-> Arduino Uno Serial Protocol (`115200` Baud, Newline-Terminated)

### Commands (Pi 5 -> Arduino Uno)
| Command | Format | Action |
| :--- | :--- | :--- |
| **Drive** | `D,<steerDeg>,<speedNorm>` | Steer `-45.0..+45.0`, speed `0.00..1.00`. `|turn| > 0.85` engages zero-radius skid-pivot. |
| **Stop** | `S` | Immediately sets `ENA = 0`, `ENB = 0`, `IN1–IN4 = LOW`. |
| **Killswitch** | `K` | Locks `killed = true` and cuts all motor power until re-armed. |
| **Re-Arm** | `R` | Clears `killed = false` and allows driving. |
| **Probe Down** | `M` | Sweeps probe servo (`A2`) to `125°` (`DOWN`). |
| **Probe Up** | `U` | Retracts probe servo (`A2`) to `30°` (`UP`). |
| **Arm Joint** | `A,<B|L|U|C>,<deltaDeg>` | Increments/decrements Base, Lower, Upper, or Claw within safe limits. |
| **Arm Home** | `H` | Resets 4-DOF arm to `Base 90°, Lower 90°, Upper 90°, Claw 45°`. |

### Telemetry Heartbeat (Arduino Uno -> Pi 5, Every `150 ms`)
```json
{"gas_raw":210,"gas_pct":14,"soil_raw":640,"soil_pct":47,"obs":0,"probe":"UP","killed":0}
```

---

## 2. Flask HTTP / CORS Endpoints (`Port 80` & `Port 5000`)

| Endpoint | Method | Description |
| :--- | :--- | :--- |
| `/` | `GET` | Serves local Neon AI Mission Control HTML dashboard. |
| `/video_feed` | `GET` | Streams `multipart/x-mixed-replace` `480×480` MJPEG HUD frames. |
| `/api/status` | `GET` | Returns rover state, camera status, AI labels, serial status, sensor telemetry, and latest soil/gas report. |
| `/api/cmd` | `POST` | Accepts JSON command objects: `{"c":"auto"}`, `{"c":"target","x":240,"y":120}`, `{"c":"drive","st":0,"sp":0.85,"mode":"down"}`, `{"c":"kill"}`, `{"c":"rearm"}`, `{"c":"stop"}`, `{"c":"mode","v":"GROUND"}`, `{"c":"sens","v":1.0}`, `{"c":"probe_down"}`, `{"c":"probe_up"}`, `{"c":"arm","j":"B","d":10}`, `{"c":"arm_home"}`. |
