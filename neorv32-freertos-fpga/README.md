# FreeRTOS on an Open-Source RISC-V Processor (NEORV32) — FPGA Internship Project

Internship project (BUT2 Electrical & Industrial Computer Engineering) carried out at the **CISIR Lab, Universiti Teknologi PETRONAS (Malaysia)**, May–July 2026.

The goal was to synthesize the open-source **NEORV32** RISC-V processor on an **Altera DE2 FPGA board**, get **FreeRTOS** running on top of it, and build a keyboard-driven demo task to validate the full chain — from VHDL synthesis to a real-time kernel executing on the target.

![System architecture](docs/images/architecture.png)

## Context

The internship's original assignment was the configuration of Mbed OS for an ARM Corstone-201 SoC on FPGA. That topic required prerequisites (TrustZone, SAU, secure memory regions) far beyond what a nine-week BUT2 internship allows, so — with my supervisor's agreement — it was rescoped toward validating the same kind of low-level software chain (boot, drivers, real-time primitives) on a simpler, fully open-source target: the NEORV32.

## What's in this repository

| Folder | Content |
|---|---|
| [`src/`](src/) | Source code of the FreeRTOS counter demo (`blinky.c`), plus the key Makefile parameters used to build it |
| [`report/`](report/) | Full internship report, in French and English (`.docx`) |
| [`docs/images/`](docs/images/) | Architecture diagram, Gantt charts, and screenshots documenting the build process and the working demo |

## Hardware & toolchain

| Component | Version |
|---|---|
| FPGA board | Altera DE2 — Cyclone II EP2C35F672C6 |
| Synthesis tool | Quartus II 13.0sp1 Web Edition (last free version supporting Cyclone II) |
| Processor core | [NEORV32](https://github.com/stnolting/neorv32) v1.13.1.6, RV32IMC |
| RTOS | [FreeRTOS](https://github.com/FreeRTOS/FreeRTOS) via [neorv32-freertos](https://github.com/stnolting/neorv32-freertos) port |
| Build environment | MSYS2 MinGW64, `riscv32-unknown-elf-gcc` 14.2.0 |
| UART loader | Tera Term, XMODEM (checksum), 19200 baud |

## The demo

`src/blinky.c` implements a single FreeRTOS task that blocks on `neorv32_uart0_getc()`, waiting for a UART character:

- **SPACE** → increments an 8-bit counter, displayed in binary on the 8 onboard LEDs and in decimal over UART
- **R** → resets the counter to 0

It's a small but concrete way to show event-driven scheduling: the task does nothing until a key is pressed, at which point the scheduler wakes it up.

![Demo running](docs/images/demo_compteur_running.png)

## Key results

| Metric | Value |
|---|---|
| Quartus compilation errors | 0 |
| FPGA logic elements used | ≈ 16% (5,500 / 33,216) |
| Final binary size | 10,496 bytes |
| FPGA programming | 100% Successful |

## Difficulties along the way

A few real obstacles came up during the build — not exhaustive, but the main ones:

- **Network restrictions** at the lab required an offline install workflow (download externally, transfer via USB drive)
- **Antivirus false positive**: Avira quarantined `msys2.exe` as a threat
- **Toolchain prefix mismatch**: the Makefile expected `riscv-none-elf-`, MSYS2 provides `riscv32-unknown-elf-`
- **Incomplete `MARCH` flag**: missing the `M`/`C` extensions in the Makefile caused a boot exception (`ERROR_EXCEPTION`) even though the hardware had them enabled

Full details, with screenshots, are in the [report](report/).

## Building it yourself

This repo contains the demo source file and the key Makefile parameters, not the full NEORV32/FreeRTOS toolchain (that lives in the upstream repos below). To reproduce the build:

```bash
git clone https://github.com/stnolting/neorv32
git clone https://github.com/stnolting/neorv32-freertos
# copy src/blinky.c into neorv32-freertos/demo/, then:
cd neorv32-freertos/demo
make exe RISCV_PREFIX=riscv32-unknown-elf-
```

The resulting `neorv32_exe.bin` is then loaded onto the board via the NEORV32 bootloader over UART (see the report for the full step-by-step procedure).

## References

- Too Jun Zheng, *Investigate the Memory Protection in Various RTOS Implementations on RISC-V Processor (NEORV32)*, MSc dissertation, Universiti Teknologi PETRONAS, 2026
- [NEORV32 documentation](https://stnolting.github.io/neorv32/)
- [FreeRTOS reference manual](https://www.freertos.org/Documentation/api-ref/)

## Supervision

- Dr. Fawnizu Azmadi Hussin — CISIR Lab, Universiti Teknologi PETRONAS
- Dr. M Zuki Yusoff — co-supervisor
