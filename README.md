# Operating System Development

Development of bareOS, a lightweight RISC-V operating system, across ten practical milestones for **CSCI-P 536: Advanced Operating Systems** at Indiana University. Originally maintained on `github.iu.edu` for coursework submissions.

Covers kernel I/O, shell implementation, system calls, preemptive multitasking, thread scheduling, synchronization, dynamic memory allocation, UART drivers, and a RAM-based filesystem.

## Getting Started

### Prerequisites

- Linux development environment (`build-essential` / `base-devel`)
- RISC-V GNU cross-toolchain
- QEMU and GDB
- Python3 and SCons

### Installing

Clone the repository and build the kernel.

```bash
git clone https://github.com/Darshula/Operating-System-Development.git
cd Operating-System-Development
scons build
```

## Running the Tests

Run the kernel tests for a selected milestone (1–10).

```bash
scons test milestone=10
```

## Running the Kernel

Boot the kernel on an emulated RISC-V machine.

```bash
scons run
```

## Built With

- C and RISC-V Assembly — Kernel implementation
- [GNU Toolchain](https://gcc.gnu.org/) — Cross-compilation
- [GDB](https://www.gnu.org/software/gdb/) — Debugging
- [QEMU](https://www.qemu.org/) — System emulation
- [SCons](https://scons.org/) — Build automation

## License

Licensed under the MIT License. See [LICENSE](LICENSE) for details.