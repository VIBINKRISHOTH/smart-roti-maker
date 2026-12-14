# 🫓 Smart Roti Maker: firmware design showcase

An automated roti-making machine controlled by an **STM32G0** microcontroller (real-time control) and an **ESP32** (display and connectivity), linked over **UART**.

> **Note:** this machine was built as part of my professional work. The production source code, schematics and company-specific details are proprietary and are **not** published here. This repo documents the **architecture and engineering approach**. The code in `examples/` is a small, generic example written from scratch for illustration.

**My role:** embedded firmware, motor control, hardware bring-up.

---

## System overview

![Roti maker system overview](docs/system_overview.svg)

## Process sequence

```mermaid
stateDiagram-v2
    [*] --> Homing: power on
    Homing --> Flour: all axes homed
    Flour --> WaterOil
    WaterOil --> Mixer
    Mixer --> Tilt
    Tilt --> Linear
    Linear --> Presser
    Presser --> Return
    Return --> [*]: roti done
```

## Firmware design decisions

| Problem | Approach |
|---|---|
| Several motors must home at the same time without blocking | Non-blocking state machine with per-axis state and microsecond timing |
| Super-loop became hard to extend and reason about | Moved to **FreeRTOS (CMSIS-RTOS v2)**: 4 tasks, event flags, a message queue |
| Keeping the controller and the UI/connectivity side separate | Dedicated UART link between the STM32 and the ESP32 |
| Detecting end positions | Reed switches read as active-LOW with pull-ups |
| Wrong motor current or wiring on stepper drivers | Systematic bring-up: current-limit calculation, coil wiring check, STEP pulse verification |
| Pin conflicts and build errors across driver files | Schematic-driven pin assignment review and modular driver layout |

## What I learned

- A non-blocking design is much easier to debug than delays scattered through the code.
- RTOS primitives (event flags, queues) keep modules decoupled, but only if task responsibilities are drawn clearly first.
- Most "firmware bugs" in motor control turn out to be wiring, current limit or pin-assignment issues. Verify the hardware first.

## Repo contents

```text
README.md                         this overview
docs/system_overview.svg          high-level system diagram
examples/homing_state_machine.c   generic non-blocking multi-axis homing example
```

## Status

Delivered as part of my professional work. This repo is a portfolio write-up.
