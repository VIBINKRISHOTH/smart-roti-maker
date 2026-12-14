<div align="center">

<img src="assets/header.svg" alt="VIBINKRISHOTH - Embedded Systems Engineer" width="100%"/>

![STM32](https://img.shields.io/badge/STM32-03234B?style=for-the-badge&logo=stmicroelectronics&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![C](https://img.shields.io/badge/Embedded_C-00599C?style=for-the-badge&logo=c&logoColor=white)
![FreeRTOS](https://img.shields.io/badge/FreeRTOS-3E8E41?style=for-the-badge)
![KiCad](https://img.shields.io/badge/KiCad-314CB0?style=for-the-badge&logo=kicad&logoColor=white)
![Altium](https://img.shields.io/badge/Altium_Designer-F5A800?style=for-the-badge)
![MATLAB](https://img.shields.io/badge/MATLAB-0076A8?style=for-the-badge)

<img src="assets/terminal.svg" alt="terminal" width="100%"/>

<img src="assets/divider.svg" width="100%" alt=""/>

</div>

## ⚙️ Flagship build: the Roti Machine

An automated roti-making machine. An **STM32G0** runs the real-time control, and an **ESP32** handles the display and connectivity over **UART**.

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

- **Non-blocking state machine** with simultaneous multi-motor homing (NEMA23, linear-actuator NEMA17, tilt NEMA17)
- Moved from a super-loop to **FreeRTOS**: 4 tasks, event flags and a message queue
- Stepper driver bring-up on **DRV8825, A4988 and TB6600**: current limiting, coil wiring, STEP pulse verification
- Reed-switch sensing (active-LOW with pull-ups), microsecond delays on **TIM2**, PWM on **TIM1**
- Safety and security features designed into the hardware
- Debugged from schematic review down to pin assignments across modular driver files

<div align="center">

<img src="assets/stepper.svg" alt="stepper motor animation" width="49%"/> <img src="assets/pwm.svg" alt="PWM animation" width="49%"/>

<img src="assets/uart.svg" alt="UART frame animation" width="100%"/>

<img src="assets/divider.svg" width="100%" alt=""/>

</div>

## 🧠 Register map (skills)

| Register | Contents |
|---|---|
| `MCU` | STM32 (CubeMX / HAL), ESP32, Raspberry Pi Pico, Arduino |
| `RTOS` | FreeRTOS, scheduler, tasks, queues, event flags |
| `PERIPH` | TIM PWM, USART, GPIO, timer-based delays, reed switches |
| `MOTION` | NEMA17 / NEMA23 steppers, DRV8825, A4988, TB6600, homing logic |
| `DISPLAY` | ILI9341 TFT, capacitive touch with GT911 |
| `PCB` | KiCad (learning), Altium Designer, DRC and ECO workflows |
| `TOOLS` | MATLAB, schematic review, hardware bring-up |

## 🔬 Builds and experiments

| Project | What it is | Status |
|---|---|---|
| **Roti machine firmware** | STM32G0 + ESP32, FreeRTOS, multi-motor control | 🟠 in progress |
| **Universal controller board** | One plug-and-play KiCad PCB for all my cooking bots | 🟠 in progress |
| **ESP32 + ILI9341 touchscreen login** | TFT touchscreen login application | 🟢 built |
| **Real-time temperature monitor** | MATLAB simulation of live sensor monitoring | 🟢 built |
| **EL817 optocoupler board** | Altium PCB with DRC and ECO sync debugging | 🟢 done |

<div align="center">

<img src="assets/divider.svg" width="100%" alt=""/>

</div>

## 🔁 main()

```c
int main(void)
{
    HAL_Init();
    SystemClock_Config();

    while (1) {
        read_datasheet();
        build();
        break_it();
        probe_the_pins();   // scope in one hand, schematic in the other
        fix_it();
        ship();
    }
}
```

## 📡 Pinout (contact)

| Pin | Signal |
|---|---|
| `PA0` | 📧 [vibinkrish01@gmail.com](mailto:vibinkrish01@gmail.com) |
| `PA1` | 💼 [linkedin.com/in/vibinkrishoth-r](https://www.linkedin.com/in/vibinkrishoth-r/) |
| `PA2` | 🐙 [github.com/VIBINKRISHOTH](https://github.com/VIBINKRISHOTH) |

<div align="center">

*Open to embedded roles, collaborations and hardware conversations.*

![Visitors](https://komarev.com/ghpvc/?username=VIBINKRISHOTH&label=VISITORS&color=39ff88&labelColor=0a0f1c&style=for-the-badge)

</div>
