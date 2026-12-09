# 🫓 Smart Roti Maker: firmware design showcase

An automated roti-making machine controlled by an **STM32F103C8** (real-time control) and an **ESP32** (connected side), talking over **USART1**.

> **Note:** this machine was built as part of my professional work. The production source code, schematics and company-specific details are proprietary and are **not** published here. This repo documents the **architecture and engineering approach**. The code in `examples/` is a small, generic example written from scratch for illustration.

**My role:** embedded firmware (STM32 + ESP32 side), motor control, hardware bring-up.

---

## System architecture

```mermaid
flowchart LR
    ESP[ESP32<br/>connectivity and UI] <-->|USART1| MCU[STM32F103C8<br/>real-time control]
    SW[Reed switches<br/>active-LOW] --> MCU
    MCU -->|STEP / DIR| DRV[Stepper drivers<br/>TB6600 · DRV8825 · A4988]
    DRV --> MOT[NEMA23 + 2x NEMA17]
    MCU --> OUT[Other actuators]
```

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
| Several motors must home at the same time without blocking | Non-blocking state machine with per-axis state and microsecond timing (TIM2) |
| Super-loop became hard to extend and reason about | Moved to **FreeRTOS (CMSIS-RTOS v2)**: 4 tasks, event flags, a message queue |
| Talking to the ESP32 reliably | Dedicated UART link (USART1) with a message-based protocol |
| Detecting end positions | Reed switches read as active-LOW with pull-ups |
| Wrong motor current or wiring on stepper drivers | Systematic bring-up: current-limit calculation, coil wiring check, STEP pulse verification on a scope |
| Pin conflicts and build errors across driver files | Schematic-driven pin assignment review and modular driver layout |

## What I learned

- A non-blocking design is much easier to debug than delays scattered through the code.
- RTOS primitives (event flags, queues) keep modules decoupled, but only if task responsibilities are drawn clearly first.
- Most "firmware bugs" in motor control turn out to be wiring, current limit or pin-assignment issues. Verify the hardware first.

## Repo contents

```text
README.md                         this overview
examples/homing_state_machine.c   generic non-blocking multi-axis homing example
docs/                             (optional) diagrams or photos that are cleared for public use
```

## Status

Delivered as part of my professional work. This repo is a portfolio write-up.
