# 🔋 IoT-Based Smart Battery Management System (BMS)

[![IEEE Publication](https://img.shields.io/badge/IEEE-Published-blue?style=for-the-badge&logo=ieee)](https://doi.org/10.1109/AKGEC62572.2024.10868732)
[![Hardware](https://img.shields.io/badge/Hardware-ESP32-red?style=for-the-badge&logo=espressif)](https://www.espressif.com/)
[![Language](https://img.shields.io/badge/Code-C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B)](https://isocpp.org/)

> **Research Paper:** This project was presented and published at the *2024 2nd International Conference on Advancements and Key Challenges in Green Energy and Computing (AKGEC)*.
>
> 📄 **[Read the Full Paper on IEEE Xplore](https://doi.org/10.1109/AKGEC62572.2024.10868732)**

---

## 📖 Project Overview

This repository contains the firmware and hardware design for an intelligent **Battery Management System (BMS)**. [cite_start]The system is designed to monitor Lithium-Ion battery packs, ensure operational safety through automated fault protection, and optimize energy usage via a **Hybrid Charging Algorithm** (Solar + AC Grid)[cite: 6, 1057].

Unlike traditional passive BMS, this system utilizes an **ESP32 microcontroller** to perform real-time State of Charge (SoC) estimation and decision-making logic, bridging the gap between embedded hardware and IoT analytics.

---

## 🚀 Key Features

* **Hybrid Charging Logic:** Automatically prioritizes renewable energy. [cite_start]The system compares Solar Voltage vs. Battery Voltage to switch between Solar Panels (Primary) and AC Mains (Secondary) [cite: 419-421].
* **Real-Time Monitoring:** Continuous tracking of critical parameters:
    * **Voltage:** 0-25V Range (Voltage Divider).
    * [cite_start]**Current:** Hall Effect Sensing via ACS712[cite: 923].
    * [cite_start]**Temperature:** Thermal monitoring via DS18B20/DHT11 to prevent thermal runaway[cite: 384, 574].
* **Automated Protection System:** Firmware-triggered relay cut-offs for safety:
    * [cite_start]**Over-Voltage:** Cut-off at >14V[cite: 399, 1054].
    * [cite_start]**Under-Voltage:** Cut-off at <9V[cite: 398, 1053].
    * [cite_start]**Over-Current:** Cut-off at >1.5A[cite: 400, 1056].
    * [cite_start]**Over-Temperature:** Cut-off at >40°C[cite: 395, 1055].
* [cite_start]**State Estimation:** Advanced algorithms to estimate **SoC (State of Charge)** and **SoH (State of Health)** [cite: 111-114, 147].

---

## 🛠️ Hardware & Tech Stack

| Component | Specification | Function |
| :--- | :--- | :--- |
| **Microcontroller** | ESP32 Dev Kit V1 | [cite_start]Central Processing Unit (Dual Core, Wi-Fi) [cite: 608, 843] |
| **Current Sensor** | ACS712 (20A) | [cite_start]Measures charging/discharging current [cite: 921] |
| **Temp Sensor** | DS18B20 / DHT11 | [cite_start]Monitors battery pack temperature [cite: 574] |
| **Relays** | 5V Single Channel | [cite_start]Actuators for switching loads/chargers [cite: 892] |
| **Display** | 16x2 LCD (I2C) | [cite_start]Local dashboard for real-time data [cite: 488] |
| **Power Source** | 18650 Li-ion Cells | [cite_start]3S Configuration [cite: 936] |
| **Design Tools** | Proteus & EasyEDA | [cite_start]Circuit Simulation and PCB Design [cite: 597, 599] |

---

## ⚙️ Logic Flow & Architecture

The firmware, written in **C++**, implements a continuous monitoring loop to ensure system stability:

1.  [cite_start]**Initialization:** Setup LCD interface and Sensor Input Pins[cite: 391].
2.  [cite_start]**Data Acquisition:** Read Analog values from Voltage, Current, and Temperature sensors[cite: 392, 393].
3.  **Safety Check:**
    ```cpp
    IF (Temp >= 40°C) OR (Voltage >= 14V) OR (Current >= 1.5A)
    -> TRIGGER RELAY CUT-OFF
    ```
    [cite_start]*[cite: 395-400]*
4.  **Charging Decision:**
    * `IF (Solar_Voltage > Battery_Voltage)` → **Activate Solar Relay**
    * [cite_start]`ELSE` → **Activate AC Relay** [cite: 412-421].

---

## 📊 Results & Visualization

* **Voltage Tracking:** Achieved precision monitoring with <2% error margin.
* [cite_start]**Thermal Safety:** Successfully cut off power within 2 seconds of detecting critical temperature (40°C)[cite: 1055].
* **Energy Efficiency:** Reduced grid dependency by prioritizing solar charging during daylight hours.

---

## 👥 Authors & Researchers

* **Yuvraj Singh Yadav**
* Nandini Tandon
* Akash
* Kaushal Mathuria
* [cite_start]**Guide:** Dr. Sanjiv Kumar (Professor, Dept. of Electrical Engineering, HBTU Kanpur) [cite: 8-10].

---

## 📜 Citation

If you find this project useful for your research, please cite our paper:

```bibtex
@INPROCEEDINGS{10868732,
  author={Kumar, Sanjiv and Yadav, Ashutosh and Yadav, Yuvraj Singh and Tandon, Nandini and Akash and Mathuria, Kaushal},
  booktitle={2024 2nd International Conference on Advancements and Key Challenges in Green Energy and Computing (AKGEC)},
  title={IoT Based Battery Management System for Electric Vehicle},
  year={2024},
  doi={10.1109/AKGEC62572.2024.10868732}
}
