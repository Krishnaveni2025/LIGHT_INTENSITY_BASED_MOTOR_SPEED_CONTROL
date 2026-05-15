# Psoc-4001s_HACKATHON_Project_1_Infineon_Technologies_India
## Light intensity-based motor speed Control

[![Language](https://img.shields.io/badge/Language-C99-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Platform](https://img.shields.io/badge/Platform-Infineon%20PSoC-orange.svg)](https://www.infineon.com/)
[![Architecture](https://img.shields.io/badge/Architecture-Bare%20Metal-red.svg)](https://en.wikipedia.org/wiki/Bare_machine)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

## 📖 Executive Summary

This repository contains a robust **Bare Metal Firmware** implementation for the **Infineon PSoC 4** microcontroller family. The system functions as a high-speed closed-loop control unit, designed to modulate Pulse Width Modulation (PWM) signals in response to analog sensor inputs.

By bypassing High-Level Abstraction Layers (HAL) and standard drives, this project demonstrates **direct register manipulation (MMIO)**, ensuring minimal memory footprint, deterministic execution timing, and maximum hardware control. It serves as a reference architecture for developing latency-critical embedded applications involving ADC sampling and Timer/Counter peripherals.

---

## ⚙️ Technical Specifications

### Core Features
- **Direct Register Access**: Full control over hardware registers (`0x40...` address space) for optimized performance.
- **Deterministic Interrupt Handling**: Custom **NVIC** configuration for high-priority timer interrupts.
- **Mixed-Signal Integration**: utilization of on-chip **SAR ADC** and **TCPWM** blocks without software overhead.

### System Architecture
The system operates on a synchronous control loop driven by a hardware timer:
1.  **Data Acquisition**: High-speed **SAR ADC** continuously samples the analog voltage at `P2.1` (V_in).
2.  **Signal Processing**: A 100Hz Timer Interrupt (Timer 2) triggers the control logic.
3.  **Hysteresis Logic**:
    - **Low-Light / Low-Voltage Condition**: ADC < 1000 $\rightarrow$ 75% Duty Cycle.
    - **High-Light / High-Voltage Condition**: ADC > 1500 $\rightarrow$ 25% Duty Cycle.
4.  **Actuation**: **TCPWM Timer 3** drives the load via `P1.2` with precision PWM.

---

## 🔌 Hardware Configuration

| Interface | Designator | Function | Configuration Details |
| :--- | :--- | :--- | :--- |
| **Analog Input** | `P2.1` | Sensor Input | SAR ADC Channel 0, Single-ended, Continuous Scan |
| **PWM Output** | `P1.2` | Actuator Control | TCPWM Line Output, Push-Pull, High-Drive |
| **Status IO** | `P5.3`, `P5.5` | System State | Digital Output, GPIO Mode |

---

## 🛠️ Development Environment

To ensure successful compilation and debugging, the following toolchain is required:

- **Cross-Compiler**: `arm-none-eabi-gcc` (GNU Arm Embedded Toolchain)
- **Debugger**: OpenOCD (Open On-Chip Debugger)
- **Build System**: GNU Make
- **IDE**: Visual Studio Code (Recommended)

### Prerequisites
Ensure that `openocd` and `arm-none-eabi-gdb` are available in your system `PATH`.

---

## 🚀 Getting Started

### 1. Clone the Repository
```bash
git clone https://github.com/yourusername/BareMetal_PSoC_Control.git
cd BareMetal_PSoC_Control
```

### 2. Toolchain Configuration
Before building, adapt the environment configuration to your local machine.

**Makefile Configuration:**
Edit `Makefile` to point to your OpenOCD installation:
```makefile
# Line 18 in Makefile
OCD = /path/to/your/openocd/bin/openocd
```

**VS Code Configuration (`.vscode/settings.json`):**
```json
{
    "OpenOCD_path": "C:\\Path\\To\\openocd.exe",
    "local_gdbPath": "C:\\Path\\To\\arm-none-eabi-gdb.exe"
}
```

### 3. Build & Flash
Execute the build script via the terminal:
```bash
make clean
make all
```
Flash the binary to the target using your preferred probe (MiniProg4, J-Link, or KitProg):
```bash
make flash
```

---

## 📂 Project Structure

```text

├── Application_Source/          # 🧠 User Application Logic
│   ├── main.c                   # Main Entry Point & Control Loop
│   ├── user_cfg.c               # Peripheral Configurations
│   └── user_cfg.h               # Configuration Headers
│
├── Device_Drivers/              # 🏎️ Low-Level Peripheral Drivers
│   ├── CLOCK/                   # System Clock Management
│   ├── GPIO/                    # General Purpose I/O
│   ├── SYSTICK/                 # System Tick Timer
│   └── TIMER/                   # TCPWM (Timer/Counter/PWM)
│
├── Debug/                       # 🏗️ Build Directory
│   ├── Makefile                 # Main Build Script (Run `make` here)
│   ├── bin/                     # Output Binaries (.hex, .elf)
│   └── [Build Artifacts]        # Object files (.o, .d) mirrored from source
│
├── Libc_Device_Support/         # 📚 C Library Support
│   ├── syscalls.c               # System calls implementation
│   └── printf_support.c         # Stdout redirection
│
├── Special_Libraries/           # 📦 CMSIS & Core Libraries
├── Startup/                     # 🚀 Boot Code
├── linker_script.ld             # 🗺️ Memory Map Configuration
├── README.md                    # 📄 Project Documentation
└── .vscode/                     # ⚙️ Editor Configuration
```
## 🎥 Project Demo

Check out the system in action by watching the demo video:

[![Watch Demo](https://img.shields.io/badge/Watch-Demo_Video-red?style=for-the-badge&logo=google-drive&logoColor=white)](https://drive.google.com/file/d/1VyCwjYyFE594sGkXN5Qvfk36E5rVzTmy/view?usp=drive_link)

> [Click here to view on Google Drive](https://drive.google.com/file/d/1VyCwjYyFE594sGkXN5Qvfk36E5rVzTmy/view?usp=drive_link)

> *If the video does not play, [click here to download](VID_20251220_133948.mp4).*
## 📄 License

This project is open-source and available under the [MIT License](LICENSE).

---
*Developed for research and educational purposes in Embedded Systems Engineering.*
