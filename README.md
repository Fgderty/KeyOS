# KeyOS

A custom 32-bit x86 operating system built from scratch with zero dependencies. The goal of this project is to gain a deep understanding of low-level computer architecture, interrupt handling, memory management, and kernel development without relying on existing frameworks. 

## 🚀 Current Status

* [x] 16-bit Real Mode bootloader (MBR, 512 bytes)
* [x] Transition to 32-bit Protected Mode (GDT, A20 line)
* [x] Modular architecture (boot/, kernel/, drivers/) and universal build pipeline (build.sh)
* [x] VGA text mode driver in Freestanding C (direct memory access at 0xB8000, hardware cursor)
* [x] Interrupt Descriptor Table (IDT) with CPU exception handling (0–31)
* [x] Programmable Interrupt Controller (Intel 8259A PIC remap to 0x20–0x2F)
* [x] PS/2 keyboard driver (IRQ 1, port 0x60) with Shift, Enter, and Backspace support
* [x] Programmable Interval Timer (PIT, IRQ 0) Configured at 100Hz, generates system ticks
* [x] Assembly Utilities — Custom `itoa` (integer to ASCII) implementation in NASM

## 🏗 Architecture Overview

- **Bootloader:** 16-bit MBR that loads the kernel from disk, enables the A20 line, sets up a flat GDT, and jumps to Protected Mode.
- **Kernel:** Written in Freestanding C (`-ffreestanding`, no libc) and linked via a custom `linker.ld`.
- **Interrupts:** Full IDT implementation. Handles hardware IRQs (Timer, Keyboard) alongside CPU exceptions.
- **Drivers:** Direct interaction with hardware via I/O ports (using custom `outb`/`inb` assembly wrappers).

## 🛠️ Tech Stack & Tools

* **Languages:** C (-ffreestanding), x86 Assembly (NASM)
* **Tools:** GCC, GNU ld, QEMU, Bash

## ⚙️ How to Build and Run

1. Ensure you have nasm, gcc, ld, and qemu-system-x86_64 installed.
2. Clone the repository: 

```bash

git clone https://github.com/Fgderty/KeyOS.git
cd KeyOS
```

3. Make the build script executable and run it: 

```bash

chmod +x build.sh
./build.sh
```

## 🗺️ Roadmap

* [x] Transition kernel development to Freestanding C
* [x] Implement 256-vector Interrupt Descriptor Table (IDT)
* [x] Remap PIC and implement PS/2 keyboard driver
* [x] Programmable Interval Timer (PIT, IRQ 0)
* [x] Static character & string parsing library
* [x] Basic interactive shell
* [ ] Memory management (Paging & W^X protection)
* [ ] Simple filesystem
