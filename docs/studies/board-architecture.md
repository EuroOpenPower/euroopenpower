# OpenPOWER Motherboard Architecture + Vortex GPU + DSP (v0.1)

> **Study document, not a decision.** This text gathers assumptions and lines of work. The project's decisions live in [`docs/decisions/`](../decisions/README.md); where they differ, the ADRs prevail. Known divergences as of 5 December 2026:
> - the closed-firmware Wi-Fi 7 module (MT7925) proposed here contradicts ADR-008 and ADR-011; free-firmware Wi-Fi options are preferred;
> - the starting CPU core chosen in ADR-001 is A2O;
> - the inter-chip link (PCIe or custom link) is not decided (see ADR-006);
> - the exception for storage drives (NVMe SSD) is defined in ADR-011.
>
> Source: working document of 4 December 2026, written by Claude (AI assistant) for Xavier Bertaux ([online version, French](https://claude.ai/artifact/1fBMaE2Y5Vzd5m3Lrn1j3m)), translated and copied here on 5 December 2026. The interactive block diagram of the online version is not reproduced here. *Version française : [architecture-carte.md](architecture-carte.md).*

## Summary

The proposed board is built around an OpenPOWER SoC connected by PCIe to a Vortex GPU and an audio DSP, with wired and wireless networking on off-the-shelf chips. A fully open hardware version is feasible for the CPU, GPU, DSP, audio and PCB. Wi-Fi 7 and Bluetooth are not today: a closed module, isolated behind a standard bus, would have to be accepted.

The hardest point is the "8 cores at 3.0 GHz" goal. No open OpenPOWER core reaches that frequency today; it is a goal for a fabricated chip (ASIC) over several years, not for a first prototype. The document therefore proposes two stages: an FPGA prototype, then an ASIC target.

Passages marked **[Assumption]** are choices made without an answer from Xavier Bertaux; questions are grouped at the end.

## Block Diagram

*(Interactive diagram "board architecture · 3 open chips, 4 buses" available in the online version.)*

The CPU has a dedicated custom link to the GPU, the DSP and the I/O chip; the GPU and DSP also exchange directly for audio. The I/O chip carries the NVMe SSDs, USB, Ethernet and Wi-Fi, without a PCIe switch. Each chip keeps its dedicated memory, which the CPU can read and write at low priority.

## OpenPOWER CPU

The best starting point for a real 3 GHz chip is IBM's A2O core, published as open source; Microwatt serves the FPGA prototype and the software ecosystem. Neither implements the full ISA 3.1 yet: upgrading is part of the work.

| Core | ISA | Type | Known frequency | Proposed use |
| --- | --- | --- | --- | --- |
| [A2O](https://github.com/OpenPOWERFoundation/a2o) (IBM, open) | Power ISA 2.07, Book III-E; to be ported to 3.0c or 3.1 | Out-of-order, SMT 1 or 2 | Targeted 3+ GHz in 45 nm; IBM estimates 2.4 to 3.9 GHz in 7 nm | Basis of the future chip's core |
| [Microwatt](https://talospace.com/2025/01/microwatt-goes-multiprocessor.html) (OpenPOWER Foundation) | Power ISA 3.x, no vectors | In-order, simple, FPU; SMP via the NCPUS option | Around 100 MHz on FPGA (approximate) | FPGA prototype, Linux boot, SoC bring-up |
| [Libre-SOC](https://www.tomshardware.com/news/libre-soc-releases-first-non-ibm-openpower-chip-in-decade) | Power ISA 3.0B + SVP64 extension | Small SoC | 180 nm test chip (2021) | Reference for vectors, not for performance |
| POWER10 / Power11 (IBM) | 3.1 | High-end | 4 GHz and above | No open RTL: outside the open hardware scope |

Microwatt is already being taped out: in December 2025, the OpenPOWER Foundation and ChipFoundry fabricated three Microwatt SoCs from their [Design Challenge](https://www.linuxfoundation.org/press/openpower-foundation-and-chipfoundry-announce-winners-of-the-microwatt-design-challenge-advancing-open-source-power-hardware). It is the shortest path to a first chip, but at low frequency.

**For 8 cores at 3 GHz.** A 7 to 16 nm node is needed, plus a shared cache hierarchy (L2 per core, common L3) and a coherent interconnect. These blocks don't exist as open source for OpenPOWER; they would be the largest part of the work. Open PDKs (SkyWater 130 nm, GF 180 nm, IHP 130 nm) don't allow 3 GHz: the final chip will use a commercial PDK under NDA, even if the RTL stays open.

**[Assumption]** CPU SoC with 2 DDR5 channels, at least one PCIe Gen4 x16 controller (GPU, DSP, network) and slow I/O (USB, SPI, I2C, UART). To my knowledge, no fully open, silicon-proven DDR5 or PCIe Gen4 controller exists today; LiteDRAM and LitePCIe cover the FPGA prototype.

## Vortex GPU and VRAM

Vortex is the most mature block of the project: version 3.0 (June 2026) adds a real 3D pipeline and ASIC synthesis flows, which fits the goal of a fabricated chip.

What [Vortex 3.0](https://www.techtimes.com/articles/318156/20260610/open-source-risc-v-gpu-vortex-30-adds-full-3d-pipeline-vulkan-asic-flows.htm) brings, according to the announcement:

- Rasterizer, texture units and output merger in synthesizable SystemVerilog RTL.
- Vulkan through a Mesa driver (`vortexpipe`), OpenCL through POCL 7.0, HIP through chipStar.
- Tensor cores (2:4 sparsity, WGMMA) and native FP32/FP64 FPU.
- Yosys and Synopsys ASIC flows, tested on ASAP7 (7 nm), SAED14 and NanGate 15 nm.
- A Command Processor that reads a command ring in host memory: the natural interface with the CPU.

What is missing for a complete graphics card:

- **VRAM controller.** Vortex uses a generic memory bus. **[Assumption]** GDDR6 VRAM (2 to 4 chips, 8 to 16 GB) for the final chip, DDR4 on the FPGA board. To my knowledge no open GDDR6 controller or PHY exists; it is a block to buy or write.
- **Video output.** A display controller (scan-out) and an HDMI or DisplayPort output are needed. Simple open controllers exist (LiteVideo, DVI/HDMI 1.4 on FPGA); HDMI 2.x and DisplayPort 1.4 require licences and fast PHYs.
- **Host interface (Xavier Bertaux's choice).** The GPU is a real separate chip, soldered on the motherboard, with its dedicated VRAM. Proposed link: PCIe Gen4 x16. The CPU accesses all of the VRAM through a resizable BAR window (Resizable BAR), and the GPU reads the command ring in system memory by DMA. In the GPU chip, the VRAM controller's arbiter gives priority to the Vortex cores; CPU accesses go at low priority, with a minimum quota so they are never blocked.
- **ppc64le Linux driver.** The Mesa driver exists, but a kernel DRM driver will be needed for the real board.

Vortex's ISA is RISC-V: the OpenPOWER CPU and the GPU will have two instruction sets. This is not a problem; it is the case for all current GPUs (see ADR-010).

## DSP56001-Style DSP

> **Update of 2026-12-05: decided by ADR-017.** The DSP will be based on **PULP** (CV32E40P RISC-V cores with the open Xpulp DSP extensions), not on a clean-room DSP56300 core. No open hardware core compatible with the DSP56000/56300 exists, only software emulators. The DSP56001 heritage is architectural, not software. The text below is kept for the record.

I found no open DSP56000-compatible core; it will have to be written. The architecture is well documented and small enough for a project of this kind.

Model reminder from the [Motorola 56000 page](https://en.wikipedia.org/wiki/Motorola_56000): 24-bit fixed-point words, two 56-bit accumulators, one program space and two separate data spaces (X and Y), 33 MHz maximum originally; the 56300 family reached 250 MHz. Open DSP cores exist for other families (TMS320C54x on [OpenCores](https://opencores.org/projects/oc54x), [jotego](https://github.com/jotego/jtdsp16)'s DSP16) and can serve as models.

Three options:

1. **Clean-room DSP56300-compatible core** (recommended). It reuses existing assembly code and the DSP56001 spirit. Realistic target: 400 to 800 MHz in 16 nm, with 2 to 4 MAC units. **[Assumption]** Motorola's 1986 patents have expired; rights to the name and documentation remain to be checked.
2. **RISC-V core with DSP extension (P-extension)**. Simpler tooling (GCC, LLVM), but DSP56k compatibility is lost.
3. **Audio on the Vortex GPU**. No extra chip, but less predictable audio latency.

**Links (Xavier Bertaux's choice).** The DSP is a separate chip with its own small memory (SRAM or SDRAM, a few MB). **[Assumption]** It is connected by PCIe Gen3 x1 or x2: the CPU sees its memory through a BAR window, and the DSP exchanges with the GPU via PCIe peer-to-peer through a PCIe switch, without going through CPU RAM. The DSP keeps priority on its own memory. On the audio side, it directly drives the I2S or TDM ports to the codec and S/PDIF. The CPU sends it commands through a queue in memory, as for the GPU.

**Audio chips.** An off-the-shelf I2S codec (for example Cirrus Logic CS42448 or TI PCM3168A for multichannel) is not open hardware, but it has no firmware and its datasheet is public. **[Assumption]** This is acceptable for the "fully open" goal.

## 2.0 to 5.1 Sound Output

Yes, a digital-to-analog converter (DAC) is needed between the DSP and the jack sockets: the DSP computes digital samples, and the DAC turns them into voltage for the speakers. A single 8-channel DAC covers everything from 2.0 to 5.1, and even 7.1.

**Proposed chain.** DSP → TDM bus (8 channels on a single data wire) → 8-channel DAC → filters and op-amps → 3 × 3.5 mm jacks: front left/right, centre and subwoofer, rear left/right. In stereo, only the first jack is used.

| Role | Candidate | Characteristics | Firmware |
| --- | --- | --- | --- |
| 8-channel DAC | [TI PCM1690](https://www.ti.com/product/PCM1690) | 24-bit, 8 to 192 kHz, I2S or TDM, configured over I2C or SPI, 113 dB dynamic range; in production (checked on 5 December 2026) | None, registers only |
| 8-out + 6-in codec | Cirrus Logic CS42448 | DAC and ADC in a single chip | None **[availability to be checked]** |
| ADC for mic and line in | TI PCM186x or equivalent | 2 to 4 channels, I2S or TDM | None **[to be checked]** |

**Other sound outputs.**

- **Over DisplayPort**: DisplayPort carries up to 8 channels of uncompressed PCM. The DSP sends sound to the GPU over their direct link, and the display or home-cinema amplifier receives it in 5.1 or 7.1 without compression or licence.
- **Optical or coaxial S/PDIF**: in PCM, it only carries stereo. 5.1 over S/PDIF requires a compressed Dolby Digital or DTS stream, whose encoders are licensed. **[Assumption]** S/PDIF limited to stereo, or removed; digital 5.1 goes over DisplayPort.

All these chips are closed but have no firmware, and their datasheets are public: they don't break the open hardware goal.

## RJ45 Networking, Wi-Fi 7 and Bluetooth

Wired networking can be almost entirely open; Wi-Fi 7 and Bluetooth Classic cannot today.

**RJ45 Ethernet (Xavier Bertaux's choice, see ADR-007).** Open hardware MAC integrated in the CPU SoC (LiteEth, or Alex Forencich's verilog-ethernet), connected over RGMII to an off-the-shelf firmware-free gigabit PHY: TI DP83867 or Microchip KSZ9031. The PHY remains a closed chip, but nothing is loaded into it and its datasheet is public.

**Wi-Fi 7.** No open hardware Wi-Fi 7 exists. The only known open Wi-Fi, the openwifi project on FPGA and software-defined radio, stops at 802.11a/g/n. An off-the-shelf M.2 2230 (key E) module would therefore be needed:

| Module | Wi-Fi | Bluetooth | Linux driver | Notes |
| --- | --- | --- | --- | --- |
| [MediaTek MT7925](https://pipci.jeffgeerling.com/cards_network/mediatek-MT7925e-wifi-7.html) | Wi-Fi 7 over PCIe | Over USB, in the same module | `mt7925e` (mt76), free; closed firmware in linux-firmware | Works outside x86 (Raspberry Pi 5): good sign for ppc64le |
| [Intel BE200](https://pipci.jeffgeerling.com/cards_network/intel-be200-wifi-7.html) | Wi-Fi 7 over PCIe | Over USB | `iwlwifi`, free; closed firmware | Also works on Raspberry Pi |
| Qualcomm FastConnect 7800 (WCN7850) | Wi-Fi 7 | Integrated Bluetooth | `ath12k`, free; closed firmware | Less common as a standalone M.2 module |

**[Assumption]** MT7925 as first choice. The M.2 slot must wire both PCIe and USB lanes, otherwise Bluetooth won't work. To my knowledge nobody has tested these modules on OpenPOWER yet: to be checked on a Talos II or Blackbird machine. *(Note of 5 December 2026: this assumption contradicts ADR-008 and ADR-011.)*

**Free-firmware options, to be studied.** They are much slower than Wi-Fi 7, but all software is open:

| Option | Standard | Max theoretical rate | Bands | Interface | Firmware |
| --- | --- | --- | --- | --- | --- |
| AR7010 + AR9280 | 802.11n, 2x2 | 300 Mbit/s | 2.4 and 5 GHz | USB 2.0 | Free ([open-ath9k-htc-firmware](https://github.com/qca/open-ath9k-htc-firmware/)) |
| AR7010 + AR9287 | 802.11n, 2x2 | 300 Mbit/s | 2.4 GHz | USB 2.0 | Free |
| AR9271 | 802.11n, 1x1 | 150 Mbit/s | 2.4 GHz | USB 2.0 | Free |
| openwifi (FPGA + software-defined radio) | 802.11a/g/n, 1 stream | About 72 Mbit/s in 20 MHz | 2.4 and 5 GHz | In the FPGA | Open RTL and software |

Rates are the standards' maxima, from memory; in practice about half is achieved, and the USB 2.0 bus caps at about 250 Mbit/s of useful throughput. The Linux [ath9k_htc](https://wireless.docs.kernel.org/en/latest/en/users/drivers/ath9k_htc.html) driver supports station, monitor and mesh modes, plus an experimental access-point mode limited to 7 clients. These chips don't do Bluetooth, and they are no longer manufactured: stock must be checked before soldering them on the board.

**Bluetooth 5.1 to 5.4.** It comes with the Wi-Fi module above, with closed firmware. For open Bluetooth, the only realistic path is Bluetooth Low Energy only: a Nordic nRF5340 or nRF54 microcontroller with Zephyr's open-source controller, connected over UART via HCI. Bluetooth Classic (A2DP headphones and speakers) is then lost, except with LE Audio. The radio remains a closed chip, but all software is open.

## Inter-Chip Links: PCIe or Custom Link

PCIe is not mandatory between CPU, GPU and DSP, since all three chips are in-house. Proposal: a custom link protocol, independent of the physical layer, which moves from a wide parallel bus at first to a fast SerDes later, without changing the drivers. PCIe remains useful for off-the-shelf peripherals (NVMe SSDs, possible Wi-Fi module). No expansion slot (ADR-014).

**The real bottleneck is VRAM, not the CPU-GPU link.** The GPU reads its textures, buffers and results from its dedicated VRAM; the link to the CPU only carries commands, data uploads and readbacks. This is why a commercial GPU loses little gaming performance with a link half as wide. The table gives orders of magnitude, computed with 0.015 to 0.06 bytes of VRAM per floating-point operation, a typical ratio for current GPUs **[estimate, from memory]**.

| Target GPU performance (FP32) | Required VRAM bandwidth | Comfortable CPU-GPU link, per direction |
| --- | --- | --- |
| 0.5 TFLOPS (Vortex today, figure to be checked) | 15 to 30 GB/s | 1 to 2 GB/s |
| 2 TFLOPS | 60 to 120 GB/s | 4 GB/s |
| 10 TFLOPS | 250 to 400 GB/s | 8 to 16 GB/s |
| 40 TFLOPS | 600 to 1,000 GB/s | 16 to 32 GB/s |

A 32-bit GDDR6 chip at 16 Gbit/s per pin provides 64 GB/s; four chips cover the "10 TFLOPS" row.

**Link options compared**

| Option | Bandwidth per direction | Open? | For | Against |
| --- | --- | --- | --- | --- |
| PCIe (LitePCIe controller) | 4 GB/s in Gen3 x4, 32 GB/s in Gen4 x16 | Open controller for FPGA; PCI-SIG standard is paid | Standard Linux drivers, compatible with any peripheral | Needs 8 to 16 Gbit/s SerDes, absent from open PDKs |
| [OpenPiton](https://mmatl.github.io/files/2016-open-piton.pdf)-style chip-to-chip bridge | 2.8 GB/s total with 2 × 32 bits at 350 MHz; more by widening | Yes (OpenPiton) | Simple, low latency, virtual channels and credits already done | Many pins, not standard |
| Custom wide parallel bus (e.g. 128-bit DDR at 400 MHz) | About 12.8 GB/s | To be written | Reachable in 130 or 180 nm without SerDes | 150 to 300 pins, tricky board routing |
| OpenCAPI / OMI | 25 Gbit/s per lane, about 25 GB/s in x8 | Specs [transferred to the CXL Consortium](https://www.theregister.com/2022/08/02/cxl_absorbs_opencapi/) in 2022; current licence to be checked | CPU-accelerator memory coherence, already used on POWER9 and POWER10 | 25 Gbit/s SerDes not open, frozen ecosystem |

**[Assumption] Layered proposal.**

1. **Transaction layer, fixed and open**: read, write and message packets, virtual channels and credit-based flow control, modelled on the OpenPiton bridge. The CPU always sees the same memory windows (VRAM, DSP memory) and the same registers: drivers never change.
2. **Interchangeable physical layer**: wide parallel bus for the FPGA prototype and the first 130 nm chip (3 to 13 GB/s), then 16 to 32 Gbit/s per lane SerDes on the fast chip (32 GB/s and more in 8 lanes).
3. **Memory priorities**: each chip keeps priority on its own memory, as Xavier Bertaux requested; accesses arriving over the link go at low priority.

With this choice, the diagram's PCIe switch would only serve off-the-shelf peripherals; the diagram will be updated once Xavier Bertaux decides.

## Topology: Dedicated Links, Not a Shared Bus

The custom bus is not shared: the CPU has a dedicated point-to-point link to each chip (GPU, DSP, I/O chip), each sized for its use. SSDs, USB and networking share the I/O chip's link, but each SSD keeps its 4 PCIe lanes there. There is no PCIe switch, since those chips often have firmware.

| Link | Required useful bandwidth, per direction | Fast chip: SerDes lanes at 32 Gbit/s | First 130 nm chip: parallel bus |
| --- | --- | --- | --- |
| CPU ↔ GPU | 16 to 32 GB/s | 4 to 8 lanes | 128-bit DDR at 400 MHz: 12.8 GB/s |
| CPU ↔ DSP | Under 1 GB/s (32 audio channels at 192 kHz and 32 bits = 25 MB/s) | 1 lane | 16 bits suffice |
| CPU ↔ I/O chip | 8 to 16 GB/s | 4 lanes | 64-bit DDR at 400 MHz: 6.4 GB/s |
| GPU ↔ DSP (optional) | Under 1 GB/s | 1 lane | 16 bits |

A 32 Gbit/s SerDes lane gives about 4 GB/s per direction and uses 4 pins (one differential pair per direction). On the CPU side, the fast chip therefore needs 9 to 13 lanes, i.e. 36 to 52 pins, versus several hundred for the first chip's parallel buses.

**Aggregation in the I/O chip.**

| Peripheral | PCIe lanes | Max bandwidth per direction |
| --- | --- | --- |
| NVMe SSD Gen4 x4 (each) | 4 | About 7 GB/s |
| NVMe SSD Gen3 x4 (each) | 4 | About 3.5 GB/s |
| 10 Gbit/s Ethernet (some day) | — | 1.25 GB/s |
| USB 3 at 5 Gbit/s | 1 | 0.6 GB/s |
| M.2 Wi-Fi 7 module | 1 | Under 1 GB/s |

**[Assumption]** The I/O chip has 3 PCIe host x4 ports for 3 SSDs, plus 2 lanes for Wi-Fi and USB 3, i.e. 14 SerDes. Software RAID (Linux md) runs on the CPU. Two Gen4 SSDs in RAID 0 give about 14 GB/s: this is what sizes the CPU-I/O link at 16 GB/s. On the first chip, the 6.4 GB/s parallel bus limits the total, but remains above a single Gen3 SSD.

## Peripherals: PCIe Host, USB and Storage

To attach an NVMe SSD or an M.2 Wi-Fi module, the CPU must be a PCIe host (root complex); this is the weak point of open hardware today.

| Block | Open project | Status | Limit |
| --- | --- | --- | --- |
| PCIe host | [openPCIE](https://github.com/mfkiwl/openPCIE) (chili-chips) | Gen2 root complex on Artix-7 FPGA, early bring-up | Still depends on Xilinx hard SerDes blocks; no ASIC target announced |
| PCIe device side (endpoint) | [LitePCIe](https://github.com/enjoy-digital/litepcie) | Mature: up to Gen3 x16 on Xilinx UltraScale+ | Designed as an endpoint; host mode undocumented; uses FPGA SerDes |
| PCIe PHY for ASIC | No known open one | — | 5 to 16 Gbit/s SerDes to buy or develop |
| USB host | SpinalHDL OHCI controller, integrated in LiteX | Works on FPGA | USB 1.1 only (12 Mbit/s) **[from memory]**; no known open USB 2.0 or 3 host |
| SATA | LiteSATA | Works on Xilinx FPGA | Uses FPGA SerDes; SATA 3 Gbit/s or 6 Gbit/s **[to be checked]** |
| SD card, eMMC | LiteSDCard | Works on FPGA, without SerDes | Slow (a few tens of MB/s) but fully open and easy in 130 nm |

**[Assumption] Consequences for the board.**

- **Xavier Bertaux's choice: no USB 1.1, eMMC or SD card**, too slow for a modern computer. An NVMe (or SATA) SSD and fast USB are needed from the first board, hence a PCIe host and SerDes from the start.
- **Firmware-free external PHYs: dead end.** The separate PHY chips that would have avoided writing a SerDes are end-of-life: [TI XIO1100](https://www.ti.com/product/xio1100) (PCIe Gen1 x1, 2.5 Gbit/s) is obsolete, [TI TUSB1310A](https://www.ti.com/product/tusb1310a) (USB 3.0 5 Gbit/s + USB 2.0 over ULPI) is "not recommended for new designs".
- **USB 2.0 (480 Mbit/s) stays simple**: an external firmware-free ULPI PHY (Microchip USB3300 or equivalent) is enough, connected to a host controller in the SoC. I know of no mature open USB 2.0 (EHCI) host controller: it probably has to be written **[to be checked]**.
- **USB 3 and beyond**: no known open xHCI host controller. Practical path: an off-the-shelf USB 3 controller chip on PCIe, chosen among those that load no firmware **[to be checked chip by chip]**.

**[Assumption] Three paths for the first board.**

1. **I/O chip on FPGA** (recommended to start). The CPU taped out in 130 nm keeps the custom parallel bus; an FPGA with integrated SerDes (Xilinx Artix-7, or Lattice ECP5-5G which has an open toolchain) acts as PCIe host with openPCIE for NVMe and the USB controller. The RTL stays open; only the FPGA's SerDes are not.
2. **In-house SerDes from the first chip.** PCIe Gen2 at 5 Gbit/s is hard in 130 nm and rather requires a 28 to 65 nm node; it is an analog project in its own right.
3. **Licensed SerDes** (Synopsys, Cadence or other) on a commercial node. Quick to integrate, but closed and expensive.

On the FPGA test board, all of this already exists: the integrated SerDes allow trying NVMe (openPCIE) and the GPU link without waiting for the chip.

**A RISC-V microcontroller to manage I/O (Xavier Bertaux's idea).** This is a good division of labour, provided the RISC-V core goes *inside* the I/O chip rather than buying a microcontroller (see ADR-011).

- **What the core does**: a small open core (VexRiscv or equivalent, a few thousand logic cells) runs free firmware handling slow, complex protocols: USB host enumeration and management, PCIe initialisation, NVMe command queues, errors. The USB host controller then becomes much simpler to write.
- **What it doesn't do**: data goes through a direct hardware path (DMA) between peripherals and CPU memory, otherwise the core limits throughput. And it doesn't replace the SerDes: the 5 Gbit/s+ physical layer remains an analog block.
- **Off-the-shelf microcontroller**: possible for USB 2.0 (some RISC-V MCUs integrate high-speed USB **[to be checked]**), but the chip, its boot ROM and often its libraries are closed, and it has no PCIe for NVMe.

**[Assumption]** I/O chip = SerDes + simplified PCIe host and USB controllers + open RISC-V core for firmware + DMA engine to the custom bus. On the first board, all of this fits in the I/O FPGA.

## DMA, Interrupts and Peripheral Isolation

Three controllers are needed in addition to the peripherals themselves; all can be open logic in the in-house chips, with no hidden ROM or firmware.

| Block | Role | Open starting point | To do |
| --- | --- | --- | --- |
| Interrupt controller | Receive interrupts (including PCIe and custom-link MSI messages) and distribute them across the 8 cores | XICS, already in [Microwatt](https://talospace.com/2025/01/microwatt-goes-multiprocessor.html) with one controller per core | XIVE, the POWER9 and POWER10 controller, handles many sources and virtualisation better; no known open RTL, to be evaluated |
| DMA engines | Copy data between peripherals and memory without occupying the CPU | LiteX and LitePCIe DMA engines; Vortex Command Processor DMA | One DMA per peripheral (GPU, DSP, NVMe, USB, Ethernet) rather than a central DMA |
| IOMMU | Restrict each DMA to the memory areas the system has opened to it | POWER model: TCE tables, already handled by Linux ppc64 | Logic to write, relatively simple |

**Why the IOMMU matters here.** Without it, a peripheral can read or write all of memory. This is the main risk with the Wi-Fi 7 module and its closed firmware: the IOMMU confines it to its buffers, which greatly reduces the backdoor risk. **[Assumption]** The IOMMU sits where the custom link enters the CPU SoC, to cover the GPU, DSP and I/O chip in a single block.

## Video Output: DisplayPort

DisplayPort is the best choice for the project, and no digital-to-analog converter is needed: HDMI and DisplayPort are digital links. A converter (RAMDAC) is only needed for an analog VGA output.

**Output chain in the GPU.**

1. **Display controller**: reads the image from VRAM, handles resolution, planes and cursor. Open and simple to write (LiteX video generators are a starting point).
2. **DisplayPort encoder**: video and audio packets, scrambling, 8b/10b coding, AUX auxiliary channel to read the display (EDID) and train the link.
3. **Serial transmitters (SerDes)**: 1 to 4 lanes at 1.62, 2.7, 5.4 or 8.1 Gbit/s depending on version.

**DisplayPort or HDMI.**

|  | DisplayPort | HDMI |
| --- | --- | --- |
| Royalty | $0.20 per product via the [Via LA](https://www.via-la.com/licensing-2/displayport) patent pool, active programme (patent list updated on 1 December 2026) | Annual membership and per-product royalty with HDMI Licensing **[from memory, to be checked]** |
| Access to the standard | Restricted to VESA members, paid membership **[to be checked]**; older versions circulate | Restricted to adopters |
| Design openness | Encoder can be published as open source | Existing open implementations (DVI/HDMI 1.4 on FPGA), but commercial use requires a licence |

DisplayPort is therefore not royalty-free, but it costs little and doesn't block an open design.

**Existing DisplayPort cores.**

| Core | Version | Licence | Notes |
| --- | --- | --- | --- |
| [Hamster's FPGA_DisplayPort](https://hackaday.com/2015/09/23/displayport-with-an-fpga) | DP 1.1 | Open source (exact licence to be checked) | VHDL, about 10,000 lines, on Nexys Video; "not production-ready" in 2015 |
| [Parretto DisplayPort](https://github.com/mfkiwl/DisplayPort) | DP 1.4a, transmitter and receiver, up to HBR3 | Source visible but paid commercial use | Not open hardware: good reference, not a base |

**[Assumption] Target version by stage.**

- **FPGA board**: DP 1.1 to 1.2 (2.7 to 5.4 Gbit/s per lane) on the FPGA's SerDes, starting from Hamster's core. Enough for 1080p and 1440p.
- **First 130 nm chip**: without SerDes, no direct DisplayPort. Video would go through the I/O chip on FPGA, or an external DP transmitter chip (often with firmware, to be checked).
- **Fast chip**: DP 1.4 over 4 HBR3 lanes (32.4 Gbit/s), i.e. 4K at 120 Hz. The same SerDes as the custom links.

**HDMI compatibility.** An active DisplayPort-to-HDMI adapter plugged into the display is enough: the board stays pure DisplayPort and pays no HDMI licence. These adapters contain a converter chip, which often has firmware; it stays in the adapter, off the board. A passive adapter (DP++) is not an option: it forces the board itself to output HDMI.

## What Is Open, Block by Block

| Block | Candidate | Open RTL or design | What stays closed |
| --- | --- | --- | --- |
| CPU core | A2O, Microwatt | Yes | Nothing; but not yet ISA 3.1 or 3 GHz |
| L2/L3 caches and 8-core interconnect | To be written | Not available | To be developed |
| DDR5 controller, PCIe Gen4 | LiteDRAM, LitePCIe (FPGA) | Yes for FPGA | Silicon PHY to buy or write |
| GPU | Vortex 3.0 | Yes | Nothing on the core side |
| GDDR6 VRAM | Micron or Samsung chips | No | Controller and PHY to buy or write |
| Video output | LiteVideo, HDMI 1.4 | Yes at low resolution | HDMI 2.x and DisplayPort licensed |
| DSP | PULP (CV32E40P + Xpulp), ADR-017 | Yes (Solderpad 0.51) | Nothing |
| Audio codec | CS42448, PCM3168A | No (chip) | No firmware |
| Ethernet | LiteEth or verilog-ethernet + DP83867 or KSZ9031 PHY | MAC yes | Closed PHY, no firmware |
| Wi-Fi 7 | MT7925 | No | Chip and firmware (Atheros options: free firmware; openwifi: fully open) |
| Bluetooth | Wi-Fi module, or nRF5340 + Zephyr | BLE software yes | Radio; Bluetooth Classic closed |
| Boot firmware | Skiboot, Petitboot (as on Talos II) | Yes | Nothing |
| PCB | KiCad | Yes | Nothing |

## Open Questions and Next Steps

Questions for Xavier Bertaux:

- [ ] Is a Wi-Fi 7 module with closed firmware acceptable, or do you prefer Bluetooth LE only, fully open, and no integrated Wi-Fi? *(Since decided: see ADR-008 and ADR-011.)*
- [x] For the DSP: compatibility with existing DSP56000/56300 code, or simply "an open audio DSP" (RISC-V + DSP extension)? *(Decided: PULP, see ADR-017.)*
- [ ] What is the GPU's intended use: desktop display, 3D games, compute (AI)? This sets the VRAM size and video output.
- [ ] Board form factor: ATX, micro-ATX, mini-ITX?
- [ ] For the FPGA prototype, do you already have an FPGA board or a budget in mind?
- [ ] Is the DSP connected to the GPU for audio over HDMI, for GPU-computed audio effects, or both?

Proposed next steps:

1. FPGA prototype: multi-core Microwatt + Vortex on one or two FPGA boards linked by PCIe, ppc64le Linux booting.
2. Write the DSP core and test it with an I2S codec on FPGA.
3. Test an MT7925 module on an existing OpenPOWER machine (Talos II or Blackbird).
4. Port A2O to ISA 3.1 and synthesise it for a first frequency estimate.
5. First test chip on an open PDK (ChipFoundry or IHP shuttle), before the 3 GHz chip.

## Sources

- [A2O, OpenPOWER Foundation repository](https://github.com/OpenPOWERFoundation/a2o)
- [Microwatt goes multiprocessor, Talospace (January 2025)](https://talospace.com/2025/01/microwatt-goes-multiprocessor.html)
- [Microwatt Design Challenge, Linux Foundation (December 2025)](https://www.linuxfoundation.org/press/openpower-foundation-and-chipfoundry-announce-winners-of-the-microwatt-design-challenge-advancing-open-source-power-hardware)
- [Libre-SOC, Tom's Hardware (July 2021)](https://www.tomshardware.com/news/libre-soc-releases-first-non-ibm-openpower-chip-in-decade)
- [Vortex 3.0, TechTimes (June 2026)](https://www.techtimes.com/articles/318156/20260610/open-source-risc-v-gpu-vortex-30-adds-full-3d-pipeline-vulkan-asic-flows.htm)
- [Motorola 56000, Wikipedia](https://en.wikipedia.org/wiki/Motorola_56000)
- [MediaTek MT7925 on Raspberry Pi](https://pipci.jeffgeerling.com/cards_network/mediatek-MT7925e-wifi-7.html)
- [Intel BE200 on Raspberry Pi](https://pipci.jeffgeerling.com/cards_network/intel-be200-wifi-7.html)
