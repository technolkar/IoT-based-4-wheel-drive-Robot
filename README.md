<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:1A1A2E,100:E94560&height=200&section=header&text=IoT%204WD%20Robot%20Car&fontSize=44&fontColor=ffffff&desc=Drive%20it%20from%20anywhere%20in%20the%20world&descAlignY=72&descSize=18&animation=fadeIn" width="100%" alt="IoT 4WD Robot Car banner"/>

### 🏎️ A four-wheel robot car you drive over the internet with your phone.

![ESP8266](https://img.shields.io/badge/NodeMCU%20ESP8266-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Blynk](https://img.shields.io/badge/Blynk%20IoT-23C48E?style=for-the-badge)
![L298N](https://img.shields.io/badge/L298N%20driver-1A1A2E?style=for-the-badge)
![C++](https://img.shields.io/badge/Arduino%20C%2B%2B-00599C?style=for-the-badge&logo=arduino&logoColor=white)

</div>

---

## 📌 At a glance

> The simplest way to see **IoT meet robotics**: a NodeMCU joins Wi-Fi, listens to buttons on a **Blynk** phone app, and drives four DC motors through an **L298N** motor driver. Because control goes through the cloud, the car can be driven **from any place with internet**.

The same NodeMCU + Blynk control idea runs my later robots, such as the [surveillance robot](https://github.com/technolkar/Multifunction-Semi-Autonomous-Vehicle-) and the [solar agriculture robot](https://github.com/technolkar/Multipurpose-Agriculture-Robot-).

---

## 🔄 How it works

```mermaid
flowchart LR
    P[📱 Blynk app] <-->|internet| B[(Blynk Cloud)]
    B <-->|Wi-Fi| N[NodeMCU ESP8266]
    N -->|IN1–IN4 + ENA/ENB PWM| L[L298N motor driver]
    L --> ML[Left motors]
    L --> MR[Right motors]
    BAT[🔋 Rechargeable battery] --> L
    BAT --> N
```

---

## 🔌 Hardware

| Part | Role |
|---|---|
| **NodeMCU (ESP8266)** | Wi-Fi + control |
| **L298N dual H-bridge** | Direction (IN1–IN4) and PWM speed (ENA/ENB) of the motor pairs |
| **4 × DC geared motors** | Drive |
| **Rechargeable battery** | Power for motors and electronics |
| **Carrier PCB** (KiCad, [`pcb/`](pcb/)) | Holds the NodeMCU and wires it to the L298N and battery |

| NodeMCU pin | L298N pin | Function |
|:---:|:---:|---|
| D1 | ENA | Left motors speed (PWM) |
| D0 · D2 | IN1 · IN2 | Left motors direction |
| D5 · D6 | IN3 · IN4 | Right motors direction |
| D7 | ENB | Right motors speed (PWM) |

> Remove the two **ENA / ENB jumper caps** on the L298N module, so the NodeMCU can control the speed.

---

## 🎮 Controls

| Blynk pin | Widget | Action |
|:---:|:---:|---|
| `V1` | Button | Right motors forward |
| `V2` | Button | Right motors backward |
| `V3` | Button | Left motors forward |
| `V4` | Button | Left motors backward |
| `V5` | Slider 0–100 | Speed of both sides |

Pressing both forward buttons drives straight; one side only turns the car.

---

## 🛠️ Carrier PCB

A two-layer carrier board designed in **KiCad**: the NodeMCU plugs into female headers, and screw terminals and a pin header connect it to the battery and the L298N module. The motors stay on the L298N's own terminals.

| Ref | Part | Connects to |
|---|---|---|
| U1 | NodeMCU v2 (Amica), on 2 × 1×15 female headers | – |
| J1 | 2-pin screw terminal | 12 V battery |
| J2 | 3-pin screw terminal | L298N +12V · GND · +5V |
| J3 | 1×6 pin header | L298N ENA · IN1–IN4 · ENB |
| C1, C2 | 100 µF + 100 nF | 5 V supply filtering for the NodeMCU |

The L298N's 5 V regulator powers the NodeMCU through `VIN` (keep the module's 5V-EN jumper fitted).

![Schematic](pcb/images/schematic.png)

| 3D view | PCB layout |
|---|---|
| ![3D view of the carrier PCB](pcb/images/pcb-3d-angle.png) | ![PCB layout in KiCad](pcb/images/pcb-layout.png) |

| Top render | 3D top view |
|---|---|
| ![Top render](pcb/images/pcb-render-top.png) | ![3D top view](pcb/images/pcb-3d-top.png) |

Open [`pcb/iot_car.kicad_pro`](pcb/iot_car.kicad_pro) in KiCad 10. The custom NodeMCU symbol and footprint are in the same folder, so everything loads after cloning.

---

## 💻 Code

[`IOT_CAR_USING_NODEMCU.ino`](IOT_CAR_USING_NODEMCU.ino):

```cpp
BLYNK_WRITE(V5) {                        // speed slider, 0-100 %
  speedPercent = constrain(param.asInt(), 0, 100);
  applySpeed();                          // PWM on ENA and ENB
}
```

<details>
<summary><b>▶ How to run it</b></summary>

1. Install the **ESP8266 board package** and **Blynk** library
2. Enter **your own** Blynk auth token and Wi-Fi details
3. Remove the ENA / ENB jumpers on the L298N, wire it as in the pin table (or use the carrier PCB) and upload
4. Add four buttons (`V1`–`V4`) and a slider (`V5`, 0–100) in the Blynk app and drive

</details>

---

<div align="center">

### 👋 Built by **Ajay Arjun Mannolkar**
[![Portfolio](https://img.shields.io/badge/Portfolio-technolkar.github.io-1A1A2E?style=for-the-badge&logo=githubpages&logoColor=white)](https://technolkar.github.io)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-ajaymannolkar-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/ajaymannolkar)
[![YouTube](https://img.shields.io/badge/YouTube-TECHNOL%20KAR-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://www.youtube.com/@TechnolkarInnovations)

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:E94560,100:1A1A2E&height=100&section=footer" width="100%"/>

</div>
