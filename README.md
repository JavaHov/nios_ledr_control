# RISC-V Hardware/Software System with HC-05 Bluetooth on DE10-Lite

A soft-core RISC-V (Nios V) system built in **Intel Quartus Prime Lite 25.1** and programmed via **Ashling RiscFree**, running on a **Terasic DE10-Lite (MAX 10 FPGA)** and communicating wirelessly via an **HC-05 Bluetooth module**.

---

## Project Overview

This project demonstrates full-stack embedded development—from custom FPGA hardware synthesis to bare-metal C firmware. It bridges a soft-core RISC-V processor with an external HC-05 Bluetooth module via UART.

### Key Features

- **Custom SoC Architecture:** Configured in Quartus Platform Designer (Qsys) with on-chip memory, JTAG UART, and a dedicated UART core.
- **Bare-Metal Firmware:** Developed and debugged in C using the Ashling RiscFree IDE.
- **Wireless Communication:** Bi-directional serial communication between Windows 11 / Android (Samsung) and the FPGA using an HC-05 Bluetooth transceiver. Purpose: Controlling the Leds on the **Terasic DE10-Lite (MAX 10 FPGA)** from both Samsung(Android) and niosv-shell, toggling leds on and off.

---

## Tech Stack & Hardware

- **FPGA Board:** Terasic DE10-Lite (Altera MAX 10 `10M50DAF484C7G`)
- **EDA & IDE:** Intel Quartus Prime Lite 25.1, Platform Designer, Ashling RiscFree IDE
- **Languages:** Verilog (Hardware), C (Firmware)
- **Peripherals:** HC-05 Bluetooth Serial Module

---

## Hardware Wiring (DE10-Lite ↔ HC-05)

| HC-05 Pin | DE10-Lite Pin (GPIO)                   | Notes                          |
| :-------- | :------------------------------------- | :----------------------------- |
| **VCC**   | `5V` (or `3.3V` depending on breakout) | Check module voltage tolerance |
| **GND**   | `GND`                                  | Common ground                  |
| **TXD**   | `PIN_V10`                              | FPGA UART RX                   |
| **RXD**   | `PIN_W10`                              | FPGA UART TX                   |

---

## Repository Structure

```text
├── hardware/           # Quartus project (.qpf, .qsf), Platform Designer (.qsys), and HDL files
├── software/           # RiscFree C source code, drivers, and BSP headers
└── README.md
```

---

## How to Build & Run

1. **Hardware Synthesis:**
   - Open the `.qpf` file in **Intel Quartus Prime**.
   - Compile the design (`Processing > Start Compilation`) to generate the `.sof` bitstream.
   - Flash the board using the **Quartus Programmer**.
2. **Firmware Deployment:**
   - Open the `software/` workspace in **RiscFree IDE**.
   - Build the project and run/debug via USB-Blaster onto the DE10-Lite (Nios V).
   - Use `niosv-terminal` and `juart-terminal` for local debugging and communication.
3. **Bluetooth Connection:**
   - Pair your device with `HC-05` (Default PIN: `1234` or `0000` — no PIN was required on Android using _Serial Bluetooth Terminal 1.52_).

---

## Challenges & Lessons Learned

- **Baud Rate Mismatch & UART Streams:** Although standard HC-05 data-mode specs cite 9600 baud, my Platform Designer UART core is currently configured to 38400 baud (the HC-05 default AT-command rate). While functional, standardizing this configuration—alongside handling blocking vs. non-blocking serial streams in C—was challenging. Accidentally opening two JTAG_UARTs in code. Correcting.
- **Character Encoding (Swedish Characters):** Handling multi-byte UTF-8 characters (`å, ä, ö`) over a standard 8-bit ASCII UART pipeline introduced temporary encoding obstacles for me, which I plan to address in a future iteration.
