# Manifesto: Bringing Back the Open, Deterministic, and Creative Personal Computer

## The Problem: An Industry That Forgot Personal Computing and Creators
Today, virtually the entire semiconductor industry—including a large part of the open-source RISC-V ecosystem—focuses on a single market: data center servers and AI accelerators.

At the same time, two major issues are undermining personal computing:
1. **Silent Fragmentation and Lock-in:** While RISC-V opened the door, individual vendors are increasingly adding proprietary, undocumented extensions, recreating the very software silos we wanted to escape.
2. **Loss of Hardware Determinism:** By cramming everything onto a single monolithic SoC where CPU, GPU, and audio processing fight over the same buses and caches, a heavy compilation job (`make -j16`) is enough to saturate the system, causing audio dropouts (*xruns*) and UI stutter.

We have lost the spirit of the legendary creative workstations of the 1980s and 1990s (such as the **Commodore Amiga** or the **Atari Falcon030** with its Motorola DSP56001): elegant architectures featuring dedicated coprocessors, smart shared memory (*Chip RAM*), and complete hardware ownership.

## Our Vision: A Modern OpenPOWER Creative Workstation
**EuroOpenPower** is a long-term, open-source collaborative initiative to design the complete architecture of a modern personal computer—auditable from end to end, free of proprietary binary blobs, and independent from Big Tech:

* **A Unified, Mature Compute Core (OpenPOWER 64-bit `ppc64le`):** We chose the **OpenPOWER** architecture, whose specification (Power ISA 3.x) is open, royalty-free, strictly governed against fragmentation, and natively supported by mainline Linux, GCC, and LLVM. Our goal is to build a multi-core *Out-of-Order* processor targeting **3 GHz** (starting from the open-source **Microwatt** core for the first chip, with an out-of-order core designed in parallel; see ADR-012).
* **A Dedicated, Deterministic Hardware Audio DSP:** Inspired by the Motorola DSP56000, our motherboard integrates a physically isolated audio subsystem (open **PULP** RISC-V cores with Xpulp DSP extensions, ADR-017, + hardware MAC/FFT accelerators + native I2S/TDM/MIDI interfaces) backed by its own dedicated SRAM (**Audio Chip RAM**). Even with the main CPU at 100% load, audio processing runs at ultra-low latency with zero dropouts.
* **An On-Board GPU with Shared "Chip RAM":** Based on the open-source **Vortex** graphics architecture (Mesa / Vulkan compatible), soldered directly onto the motherboard with dedicated VRAM, yet directly memory-mapped into the OpenPOWER CPU's address space—eliminating unnecessary memory copies.
* **A 100% Open, Repairable Motherboard:** Open schematics (**CERN-OHL-S v2**, strongly reciprocal), open internal interconnects (**TileLink / Wishbone**), and an open-source Baseboard Management Controller (BMC).

## The Board at a Glance
Simplified integration diagram, as the project sees it today. Dotted lines are proposals still open; legend and details in [`docs/studies/integration-diagram.md`](docs/studies/integration-diagram.md).

```mermaid
flowchart TB
    DRAM[("System DRAM")]
    FLASH[("Boot SPI flash")]

    subgraph SOC["OpenPOWER CPU SoC"]
        CPU["Microwatt CPU, 8 cores<br/>coherent L2/L3 caches"]
        IOMMU["Mandatory IOMMU (ADR-015)<br/>single gate for all DMA"]
        CPU --- IOMMU
    end

    DRAM <--> CPU
    FLASH --> CPU

    subgraph GPUC["GPU chip"]
        GPU["Vortex GPU"]
        VRAM[("Dedicated VRAM")]
        GPU <--> VRAM
    end

    subgraph DSPC["DSP chip"]
        DSP["Audio DSP (PULP)"]
        DMEM[("Small dedicated memory")]
        DSP <--> DMEM
    end

    subgraph IOC["I/O chip"]
        IO["Open RISC-V core + DMA"]
    end

    IOMMU <-.->|"custom link 16 to 32 GB/s (proposed)"| GPU
    IOMMU <-.->|"custom link, under 1 GB/s (proposed)"| DSP
    IOMMU <-->|"point-to-point link 8 to 16 GB/s"| IO
    DSP <-.->|"audio (proposed)"| GPU

    GPU --> DP["DisplayPort output"]
    DSP --> DAC["8-channel DAC<br/>2.0 to 5.1 jacks"]
    IO --> NVME["3 × M.2 NVMe PCIe x4"]
    IO --> USB["Fast USB"]
    IO --> ETH["Ethernet RJ45<br/>firmware-free PHY"]
    IO -.-> WIFI["M.2 Wi-Fi (proposed choice)"]
    IO --> BT["Bluetooth"]

    NOPCI["No PCI/PCIe expansion slots (ADR-014)"]
```

## Roadmap: Long-Term, Pragmatic, and Build-to-Order
This project is built as a long-term technical commons—without commercial rush or artificial deadlines. We validate every block in simulation before committing hardware funds, and future physical manufacturing (FPGA Compute SOM, then ASIC SOM) will strictly follow a **build-to-order / pre-order** model once prototypes are validated.

## Call for Contributors
We are looking for volunteers: why the project exists, who we need and good first work items are in [`docs/outreach/call-for-contributors.md`](docs/outreach/call-for-contributors.md). Then see `CONTRIBUTING.md`, `docs/memory-map.md`, and `docs/decisions/` to get started.

## Getting Started

A single clone is enough: the external cores (Microwatt, Vortex, A2O, PULPissimo) are not Git submodules but [FuseSoC](https://github.com/olofk/fusesoc) libraries, fetched at the commits pinned in [`fusesoc.conf`](fusesoc.conf) (see ADR-013).

```sh
# 1. Clone this repository (it uses SHA-256: use a recent Git, tested with 2.43)
git clone https://github.com/EuroOpenPower/euroopenpower.git
cd euroopenpower

# 2. Install FuseSoC (>= 2.0; tested with 2.4.7), ideally in a virtual environment
python3 -m venv .venv && . .venv/bin/activate
pip install fusesoc

# 3. Fetch the pinned cores (Microwatt, Vortex, A2O, PULPissimo) into fusesoc_libraries/ (run from the repository root)
fusesoc library update

# 4. Optional: Vortex's own dependencies (FPU, simulators), only needed to build or simulate Vortex
git -C fusesoc_libraries/vortex submodule update --init --recursive
```

`fusesoc_libraries/` is ignored by Git. Licences of these dependencies: [`NOTICE.md`](NOTICE.md) and [`docs/studies/vortex-dependency-licences.md`](docs/studies/vortex-dependency-licences.md). To change a pinned version, edit `sync-version` in `fusesoc.conf` through a pull request.

### Troubleshooting

* **Python too recent (e.g. Fedora 45 with Python 3.15):** `pip install fusesoc` succeeds, but `fusesoc library update` fails with Python errors. Use Python 3.12 in a virtual environment (reported to work on Fedora 45; FuseSoC 2.4.7 also tested with Python 3.13):
  ```sh
  sudo dnf install python3.12            # Debian/Ubuntu: sudo apt install python3.12-venv (if available)
  python3.12 -m venv ~/.venv-eop
  source ~/.venv-eop/bin/activate
  pip install fusesoc
  fusesoc library update
  ```
* **Only Microwatt is fetched:** your clone predates the addition of Vortex and A2O to `fusesoc.conf`. Update it first with `git pull`, then run `fusesoc library update` again.

### Windows

**Recommended: WSL2 with Ubuntu.** The whole toolchain (FuseSoC, GHDL, Verilator, Yosys, cocotb) is designed for Linux. In PowerShell (as administrator): `wsl --install -d Ubuntu`, restart, open "Ubuntu", then follow the steps above unchanged (`sudo apt install git python3-venv` first if needed). Work inside the Linux file system (`~/`), not under `/mnt/c/`, which is much slower.

**Without WSL (FuseSoC only):** install Python from [python.org](https://www.python.org/downloads/windows/) and tick "Add python.exe to PATH", and install a recent [Git for Windows](https://git-scm.com/download/win). Then, in PowerShell:

```powershell
git clone https://github.com/EuroOpenPower/euroopenpower.git
cd euroopenpower
py -m venv .venv
.venv\Scripts\Activate.ps1      # if refused: Set-ExecutionPolicy -Scope CurrentUser RemoteSigned
py -m pip install fusesoc
fusesoc library update
```

The Git Bash (MinGW64) shell also works. These Windows steps have not been tested by the project yet; please report any problem.

## License
* **Hardware** (chip RTL, schematics, PCB): **CERN-OHL-S-2.0**. The permissive CERN-OHL-P is excluded.
* **Firmware, bootloaders and tools**: **GPL-3.0-or-later**. Linux kernel drivers: GPL-2.0 as required upstream; Mesa drivers: MIT.
* **Third-party cores** keep their original licence: Microwatt under CC-BY-4.0, IBM A2O/A2I under Apache-2.0 as modified by IBM, Vortex under Apache-2.0.

See `LICENSE`, `LICENSES/`, `NOTICE.md` and the decision record `docs/decisions/` ADR-009.
