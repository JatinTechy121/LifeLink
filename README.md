<div align="center">

# LifeLink
### One Press. One Location. Immediate Action.

*Standalone 4G LTE + GNSS Emergency SOS Wearable*

![Stage 3](https://img.shields.io/badge/Stage_3-Functional_Prototype-1f883d?style=flat-square)
![Competition](https://img.shields.io/badge/Vishwakarma_Awards-Innovation_Track-0969da?style=flat-square)
![Hardware](https://img.shields.io/badge/ESP32_Classic-Simcom_A7672S-d97706?style=flat-square)
![Library](https://img.shields.io/badge/Firmware-TinyGSM-8250df?style=flat-square)

<br>

<img src="Working%20and%20testing%20Photos%20/JPG/Prototype.jpeg" alt="LifeLink Breadboard Prototype" width="68%">

<br><br>

</div>

> **Wear • Alert • Protect** — Engineered to dispatch instant distress alerts and live GPS coordinates to multiple trusted contacts over 4G LTE—completely without a smartphone.

<br>

## Overview

In critical emergencies, smartphones often fail when seconds matter most—they get locked, left behind, or out of reach. **LifeLink** removes phone dependency with an independent wearable built on three core principles:

* **Safety:** A single discreet press alerts **all** registered contacts simultaneously with live coordinates, escalating automatically if unacknowledged.
* **Efficiency:** On-demand cellular activation preserves battery life for dependable everyday readiness.
* **Privacy First:** Zero continuous background tracking—location capture activates strictly on SOS trigger and stops once resolved.

<br>

## Presentation Concept vs. Breadboard Prototype

Our pitch deck presents the final **SOS Safety Bracelet** form factor. To validate the exact electronics and cellular alert pipeline live before custom PCB miniaturization, we built a **LiPo-powered breadboard demonstration model**:

| Layer | Target Wearable *(Pitch Deck)* | Live Demonstration Build *(Current)* |
| :--- | :--- | :--- |
| **Form Factor** | Compact wrist-worn bracelet with protective casing | Full-scale breadboard bench setup for live testing |
| **Controller** | Custom miniaturized microcontroller PCB | `ESP32 Classic` (`ESP32-WROOM-32`) |
| **4G & GNSS** | Integrated low-profile cellular + GPS module | `Simcom A7672S` (4G LTE + GNSS) |
| **Firmware Stack** | Embedded C++ cellular & GNSS state machine | Arduino C++ with `TinyGSM` library |
| **Interface** | Discreet long-press button, LED & haptic motor | Breadboard tactile SOS switch & serial status |
| **Power** | Slim rechargeable LiPo cell with USB-C charging | Standalone `3.7V LiPo Battery` |

<br>

## System Architecture

```mermaid
flowchart LR
    A[1. SOS Button Press] --> B[2. GNSS Location Fix]
    B --> C[3. 4G SMS via TinyGSM]
    C --> D{4. Acknowledged?}
    D -- Yes --> E[Emergency Resolved]
    D -- No / Timeout --> F[5. Auto-Escalate to Authorities]
```

### Hardware Pinout
| ESP32 Classic Pin | Connected Module | Function |
| :--- | :--- | :--- |
| `GPIO 16` (`RX2`) | Simcom A7672S `TX` | Hardware UART2 Receive (`115200 bps`) |
| `GPIO 17` (`TX2`) | Simcom A7672S `RX` | Hardware UART2 Transmit (`115200 bps`) |
| `3.3V / GND` | Module & Switch Rails | Regulated power & common ground |

<br>

## Setup & Flashing (Arduino IDE)

1. **USB-to-UART Driver:** Install the **Silicon Labs CP210x Universal Windows Driver** (`silabser.inf`) so Windows recognizes the ESP32 Classic COM port.
2. **Board & Library:** Select **`ESP32 Dev Module`** in Arduino IDE and install the **`TinyGSM`** library via Library Manager.
3. **Configuration:** Open `Firmware/lifelink.ino`, replace the placeholder numbers (`+91XXXXXXXXXX`) in `contacts[]` with local test numbers, and flash at **`115200` baud**.

<br>

## Testing & Development Gallery

| Session 1 | Session 2 | Session 3 |
| :---: | :---: | :---: |
| <img src="Working%20and%20testing%20Photos%20/JPG/JPG1.jpg" width="250"> | <img src="Working%20and%20testing%20Photos%20/JPG/JPG2.jpg" width="250"> | <img src="Working%20and%20testing%20Photos%20/JPG/JPG3.jpg" width="250"> |

<br>

## Repository Structure

```text
LifeLink/
├── Firmware/                         # ESP32 Classic + TinyGSM firmware source code
├── Working and testing Photos /JPG/  # Prototype hardware & testing documentation
└── README.md
```

<br>

## Roadmap

- [x] Configure `ESP32 Classic` (`CP210x` UART) and `Simcom A7672S` at `115200 bps`
- [x] Implement simultaneous multi-contact 4G LTE SMS dispatch using `TinyGSM`
- [x] Assemble standalone LiPo-powered breadboard prototype with tactile SOS switch
- [ ] Append live GNSS coordinates (`AT+CGNSSINFO`) to the automated SOS payload
- [ ] Implement recipient acknowledgement check and timed escalation logic
- [ ] Fabricate custom compact PCB and wrist enclosure

<br>

## Team LifeLink

**Jatin Patiye** • **Devshri Mehere** • **Mihir Waghmare** • **Monali Chandanbawane** • **Anshi Pandey**
