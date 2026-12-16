# 🫓 Smart Kitchen Bot (Roti Maker): firmware design showcase

A fully automated roti-making machine. An **STM32G071RB** is the main controller, and an **ESP32** handles the display, UI and connectivity over **UART**. The machine is currently in its **pilot run**.

> **Note:** this machine was built as part of my professional work. The production source code, schematics and company-specific details are proprietary and are **not** published here. This repo documents the **architecture and engineering approach**. The code in `examples/` is a small, generic example written from scratch for illustration.

**My role:** I own the STM32 firmware, including the bootloader, sequence control, safety interlocks and motor drivers.

---

## System overview

![Roti maker system overview](docs/system_overview.svg)

## Results

| What | Result |
|---|---|
| Cycle time | **60 seconds** per roti |
| Safety stop response | **20 ms**, verified |
| Hardware integrated | **10+** sensors, motors and actuators |
| Firmware updates | Over the air (OTA), no physical reprogramming |
| Status | Pilot run |

## How the firmware is organised

```mermaid
flowchart LR
    T[1 ms timer tick] --> S[Scheduler]
    S --> A[Section A<br/>flour dispense to flip]
    S --> B[Section B<br/>linear press, heat and fan]
    A <-->|flag handshake| B
    S --> SAFE[Safety interlocks]
    SAFE -->|fault| STOP[Stop actuators]
```

## Firmware design decisions

| Problem | Approach |
|---|---|
| Two mechanical sections must run in parallel | A **2-state sequence controller** on a **1 ms timer scheduler**, with flag and interrupt-driven synchronisation |
| Race conditions between the two sections | **Flag-based handshake** between the state machines |
| Updating machines without opening them | A **bootloader with OTA updates** for the STM32G071RB |
| Protecting the machine and the user | Safety interlocks: over-temperature cutoff (MF58 thermistor), overcurrent trip (ACS712) and actuator overtravel prevention, with a verified 20 ms stop response |
| Keeping the controller and the UI separate | The ESP32 handles display, UI and connectivity, linked to the STM32 by a **UART protocol I defined** |
| Driving different motors and sensing the process | TB6600 and DRV8871 motor drivers, an MF58 thermistor for heat control, a 5 kg load cell, and the ACS712 20 A sensor for overload protection |
| Checking the timing is really right | Oscilloscope-level timing verification |

## What I learned

- Parallel sections need explicit synchronisation. Flags and handshakes turned vague race conditions into something I could reason about.
- Safety logic must run on every tick, before anything else, so a fault always wins.

## Repo contents

```text
README.md                       this overview
docs/system_overview.svg        high-level system diagram
examples/timer_scheduler.c      generic example: 1 ms scheduler, two parallel state machines, safety check
```

## Status

In pilot run as part of my professional work. This repo is a portfolio write-up.
