# Call for volunteer contributors

*Version française : [appel-contributeurs.md](appel-contributeurs.md). How to use these texts (where to post, each venue's rules): [README.md](README.md).*

> **Status:** proposed draft, to be reviewed and posted by Xavier Bertaux. Nothing has been posted yet. The texts are meant to be copied and pasted; adapt freely.

This file contains:

1. [The long text (reference text)](#1-long-text-reference-text)
2. [Good first work items](#2-good-first-work-items)
3. [Versions per audience](#3-versions-per-audience): OpenPOWER, Microwatt/LiteX/FuseSoC, Mesa and dri-devel, Hacker News, Reddit, LinkedIn, mailing lists, analog design and open PDKs
4. [The very short version](#4-very-short-version-social-media-signature)

---

## 1. Long text (reference text)

### EuroOpenPower: a fully open computer, from transistor to driver. We are looking for volunteers.

EuroOpenPower is a long-term volunteer project to design a complete computer in which **everything** is published and auditable: the processor, the GPU, the motherboard and the firmware. No binary blobs, no microcontroller with a closed ROM, no custom instructions. The project started in France, is led by Xavier Bertaux, and is looking for its first contributors.

**To be clear from the start:** nothing has been manufactured yet. Today the repository holds a register of 16 dated, reasoned architecture decisions (ADRs), feasibility studies in French and English (CPU, motherboard, GPU, foundry options, server variant, licensing), and our forks of Microwatt, Vortex and A2O, pulled in through FuseSoC. There is no in-house RTL and no board yet. We promise no dates. This is exactly the right time to shape the design.

#### Why this project

**1. Real independence for Europe, from hardware to software.**
European leaders talk about digital sovereignty, yet so-called "sovereign" datacentres are built on machines designed outside the European Union, with firmware nobody can audit, and often run on non-European services. That is not independence. EuroOpenPower aims to provide a fully open hardware base, designed in Europe, that anyone can verify. Contributions from outside the EU are welcome without reservation, but the rule is the same for everyone: nobody changes the specification, no backdoors, all firmware published and auditable.

**2. Consumers abandoned by the big graphics card makers.**
The main GPU vendors are redirecting their production and effort towards AI, which is more profitable, at the expense of the users who built their success over many years. Nothing guarantees that a few years from now any vendor will still care about consumers. An open GPU stays available: any manufacturer can build cards on it, provided it respects the licence and adds nothing closed. The project is not against AI; it wants to give users hardware designed for them again.

**3. OpenPOWER: one common open standard rather than a patchwork of extensions.**
We chose the Power ISA (OpenPOWER, `ppc64le`) for the main processor, not RISC-V. RISC-V paved the way, and we use it too (the Vortex GPU and the I/O core are RISC-V). But for the main processor, the RISC-V ecosystem is drifting towards vendor-specific extensions, some closed or paid, which recreate incompatible software silos. OpenPOWER enforces one common, royalty-free standard governed by the OpenPOWER Foundation: software written for the standard runs on every compliant implementation. We forbid ourselves any custom instruction (ADR-004). Finally, the Power ISA comes from the server world: `ppc64le` Linux, GCC, LLVM, skiboot and petitboot already exist and are mature. That makes **one platform, from the workstation to the datacentre**, possible.

#### The philosophy

* **Specialised coprocessors,** in the spirit of the machines that shaped computing (SGI, Amiga, the Atari Falcon and its DSP56001, Archimedes), but in modern hardware. This is not a retro-gaming project: we care about the architecture, not the nostalgia.
* **Total openness before performance** (ADR-008). When we must choose, we choose open.
* **No closed firmware on the board** (ADR-011). Only firmware-free parts (PHYs, register-configured DACs) are tolerated.
* **A fixed platform, without PCI/PCIe expansion slots** (ADR-014): one hardware configuration to support; only M.2 SSDs remain.

#### Target architecture

* **CPU**: OpenPOWER, Power ISA 3.1, aiming for 8 cores with coherent L2/L3 caches. First chip based on **Microwatt** (ADR-012), with an out-of-order core designed in parallel to eventually target 3 GHz on an advanced node.
* **GPU**: separate chip based on **Vortex** (RISC-V, Apache 2.0) with its own VRAM, accessible by the CPU; open APIs Vulkan and OpenCL, plus desktop OpenGL (ADR-016). Long-term goal: the level of a current consumer graphics card.
* **Audio DSP**: separate chip in the spirit of the DSP56001, with its own memory, linked to the sound output (2.0 to 5.1) and to the GPU.
* **Motherboard**: RJ45 Ethernet (open MAC, firmware-free PHY), NVMe, fast USB, DisplayPort; firmware-free Wi-Fi and Bluetooth under study.
* **Path**: FPGA first to validate, then a fabricated chip (ASIC). The studies consider IHP's open-source 130 nm for a first test chip, then GF 22FDX in Dresden, then an advanced node with a European fallback.

#### How the project works

* **Volunteer-run, no time pressure.** We ship when it is ready.
* **Everything is recorded.** Every decision has an ADR: what was decided, why, the rejected options, who decided and when. Every document exists in French and English.
* **Licences**: CERN-OHL-S-2.0 for hardware, GPL-3.0-or-later for firmware, GPL-2.0 for kernel drivers and MIT for Mesa (ADR-009). Commits are signed off (DCO).
* **Funding planned through pre-orders**, no investors: first an FPGA board, used for one to two years in real conditions to gather feedback, then the fabricated version, with a discount for those who tested the FPGA board.
* **Planned governance**: a French non-profit association (loi 1901), then a Swiss association if the project grows, to stay geopolitically independent. Nothing has been set up yet.

#### Who we are looking for

* **Analog and mixed-signal design, PHY design** *(the rarest profile, and the most needed)*: LPDDR4/LPDDR4X and DDR memory PHYs, SerDes (PCIe Gen3 for the NVMe SSD), PLL/DLL, impedance calibration, I/O, on an open PDK (IHP SG13G2) then GF 22FDX. Today no open, tapeout-ready memory PHY or SerDes exists: it is the hard problem for the ASIC ([PHY study](https://github.com/EuroOpenPower/euroopenpower/blob/main/docs/studies/open-phys.md)). The FPGA phase does not need one, which leaves time to build this group. Even a one-off opinion on feasibility helps.
* **RTL / VHDL**: Microwatt (multi-core, coherent caches, moving to ISA 3.1), out-of-order core, VMX/VSX vector units, IOMMU, controllers (USB, Ethernet).
* **ASIC physical design**: synthesis, place and route, open flows (LibreLane, OpenROAD, Yosys) and commercial ones.
* **FPGA**: multi-core port to Lattice ECP5 (open toolchain) and large FPGAs, SerDes, PCIe.
* **Board / PCB**: KiCad, FPGA carrier board, audio chain, power, signal integrity.
* **Firmware**: skiboot and petitboot, free firmware for the RISC-V I/O core.
* **Linux kernel**: DRM/KMS drivers, IOMMU (TCE), sound (ALSA).
* **Mesa / Vulkan / OpenGL**: Vortex stack (vortexpipe), CTS conformance, Zink, NIR/LLVM compilers.
* **DSP**: architecture of an open audio DSP, real-time signal processing.
* **Verification**: cocotb, Verilator, GHDL, continuous integration.
* **Documentation and translation** FR ↔ EN (and other languages).
* **Legal**: association statutes, licences, patents, trademarks.

You don't need to be an expert in everything. One afternoon a month counts. The project's pace will mostly depend on how many engineers join, in RTL as well as analog.

#### Where to start

1. Read the [README](https://github.com/EuroOpenPower/euroopenpower) and the [decision register](https://github.com/EuroOpenPower/euroopenpower/tree/main/docs/decisions).
2. Pick a work item from the ["good first issue" issues](https://github.com/EuroOpenPower/euroopenpower/issues?q=is%3Aissue+is%3Aopen+label%3A%22good+first+issue%22) and say so by commenting on the issue, or propose your own with the "Propose a work item" template.
3. Open a *pull request* when the work is ready. To change a decision, propose an ADR.

Repository: **https://github.com/EuroOpenPower/euroopenpower**

---

## 2. Good first work items

Taken from the repository's studies. None has started yet. Each item has its own bilingual GitHub issue (goal, first steps, definition of done): click its number, or see [all "good first issue" issues](https://github.com/EuroOpenPower/euroopenpower/issues?q=is%3Aissue+is%3Aopen+label%3A%22good+first+issue%22). Each fits in a few weeks of volunteer work and produces a publishable result, even a negative one.

| # | Work item | Skills | Source |
| :-- | :-- | :-- | :-- |
| [1](https://github.com/EuroOpenPower/euroopenpower/issues/23) | Synthesise Microwatt on the open IHP SG13G2 PDK (130 nm) and publish the measured area and frequency. This is the first concrete, free action recommended by the foundry study. | ASIC, LibreLane / OpenROAD | [Foundry options](../studies/foundry-options.md) |
| [2](https://github.com/EuroOpenPower/euroopenpower/issues/24) | Run Microwatt (one core: the CPU study estimates an ECP5 fits only one) on a Lattice ECP5 board with the open toolchain (Yosys, nextpnr) from our FuseSoC fork, boot Linux, document every step. | FPGA, VHDL | [ADR-012](../decisions/012-microwatt-cpu-base-en.md), [ADR-013](../decisions/013-microwatt-fork-fusesoc-dependency-en.md) |
| [3](https://github.com/EuroOpenPower/euroopenpower/issues/25) | Gap analysis between Microwatt (ISA 3.0) and ISA 3.1: the SFFS subset first, then the "Linux" subset with VMX/VSX. | Power architecture | [CPU feasibility](../studies/cpu-feasibility-study.md) |
| [4](https://github.com/EuroOpenPower/euroopenpower/issues/26) | Set up the cocotb / Verilator test infrastructure in `sim/` and GitHub continuous integration. | Verification, CI | `sim/` (empty today) |
| [5](https://github.com/EuroOpenPower/euroopenpower/issues/27) | Reproduce the Vortex CI under SimX (Vulkan, OpenCL, graphics tests) and publish the results. | Linux, CI | [Vortex graphics support](../studies/vortex-graphics-support.md), G1 |
| [6](https://github.com/EuroOpenPower/euroopenpower/issues/28) | Get a public, reproducible commit of Vortex's Mesa fork, fork it into the organisation and pin it. | Git, Mesa | same, G3 |
| [7](https://github.com/EuroOpenPower/euroopenpower/issues/29) | Run the Vulkan CTS and the OpenCL CTS under SimX; publish the failure list. | Vulkan, OpenCL | same, G4 |
| [8](https://github.com/EuroOpenPower/euroopenpower/issues/30) | Build the Vortex stack (LLVM, Mesa/vortexpipe, PoCL, runtime) for `powerpc64le-linux-gnu` and run SimX on a ppc64le host (QEMU or a POWER machine). | Toolchains | same, G2 |
| [9](https://github.com/EuroOpenPower/euroopenpower/issues/31) | Try Zink on top of vortexpipe for desktop OpenGL; measure the version reached. | Mesa, OpenGL | same, G6 |
| [10](https://github.com/EuroOpenPower/euroopenpower/issues/32) | Specify the Vortex Linux DRM driver and the display controller (VRAM scan-out, DisplayPort, KMS). | Kernel, DRM/KMS | same, G7-G8 |
| [11](https://github.com/EuroOpenPower/euroopenpower/issues/33) | AXI (Vortex) to TileLink (VRAM) bridge with its tests, compliant with `docs/memory-map.md`. | RTL, verification | same, G9 |
| [12](https://github.com/EuroOpenPower/euroopenpower/issues/34) | Specify the TCE-table IOMMU (POWER model, already handled by Linux ppc64). | RTL, kernel | [Board architecture](../studies/board-architecture.md), ADR-015 |
| [13](https://github.com/EuroOpenPower/euroopenpower/issues/35) | Evaluate firmware-free Wi-Fi: AR9271 (open-ath9k-htc-firmware) and AR7010 + AR9280/AR9287; measure throughput and driver state. | Linux, networking | [Register, open topics](../decisions/README.md) |
| [14](https://github.com/EuroOpenPower/euroopenpower/issues/36) | Survey open USB 2.0 (EHCI) host controllers, or estimate the effort to write one. | RTL, USB | [Board architecture](../studies/board-architecture.md) |
| [15](https://github.com/EuroOpenPower/euroopenpower/issues/37) | Reference KiCad schematic of the audio chain (TI PCM1690 8-channel DAC over TDM, three jacks). | PCB, audio | same |
| [16](https://github.com/EuroOpenPower/euroopenpower/issues/38) | Study integrating the audio DSP on PULP (ADR-017): CV32E40P alone, PULPissimo or PULP cluster; Xpulp support in GCC/LLVM; licence inventory. *(Replaces the clean-room DSP56300 study.)* | DSP, RTL, tools | same |
| [17](https://github.com/EuroOpenPower/euroopenpower/issues/39) | Evaluate the skiboot + petitboot boot chain on Microwatt. | Firmware | [Server variant](../studies/server-variant.md) |
| [18](https://github.com/EuroOpenPower/euroopenpower/issues/40) | Review and translate documentation; draft the association's statutes; complete `NOTICE.md`. | Writing, legal | `NOTICE.md` |
| [19](https://github.com/EuroOpenPower/euroopenpower/issues/50) | First open PHY building block on the IHP SG13G2 PDK: simple DDR I/O, PLL/DLL or impedance calibration, in simulation, aiming at a shuttle. For analog designers. | Analog, mixed-signal, SPICE | [PHY study](../studies/open-phys.md) |

---

## 3. Versions per audience

### 3.1 OpenPOWER Foundation (forum, mailing list, chat channels)

**Title:** EuroOpenPower: a fully open OpenPOWER system (Microwatt, Vortex GPU, audio DSP), looking for volunteer contributors

Hello everyone,

I am starting EuroOpenPower, a long-term volunteer project to design a fully open computer around the Power ISA: an 8-core Power ISA 3.1 CPU with coherent L2/L3 caches, based on Microwatt for the first chip, a separate Vortex-based GPU with its own VRAM, and a dedicated audio DSP. No blobs, no microcontroller with closed firmware, and no custom instructions: we stay strictly within the approved ISA and do not use the sandbox space (ADR-004).

Why OpenPOWER: we want one common, open, royalty-free standard without vendor-specific closed extensions, and the server heritage (skiboot, petitboot, `ppc64le` Linux) that allows one platform from workstation to datacentre. The underlying motivation is real digital independence for Europe, with hardware that can be audited end to end.

Honest status: nothing is manufactured. We have 16 documented architecture decisions, feasibility studies (CPU, foundry options, server variant) and our Microwatt and A2O forks pinned through FuseSoC. No dates promised.

We are especially looking for people who know Microwatt, ISA 3.1 (compliancy subsets, VMX/VSX), skiboot/petitboot and physical design. Good first items: synthesising Microwatt on the IHP SG13G2 PDK, Microwatt on ECP5 with the open toolchain, an ISA 3.0 → 3.1 gap analysis.

Repository: https://github.com/EuroOpenPower/euroopenpower
Criticism of our choices is welcome, especially if we misunderstood something about the ISA.

Xavier Bertaux

### 3.2 Microwatt, LiteX and FuseSoC communities

**Title:** Multi-core Microwatt as the base of a fully open 8-core chip: feedback and help welcome

Hello,

EuroOpenPower picked Microwatt as the CPU base for its first chip (ADR-012). Our fork is pulled in through FuseSoC, pinned by commit (ADR-013). Goal: 8 cores, coherent L2/L3 caches (P-Mesh/OpenPiton is one lead), first on FPGA, then a test chip on an open PDK (IHP SG13G2), then GF 22FDX.

We have practical questions and open work items:
* synthesise Microwatt on IHP SG13G2 and publish area and frequency;
* run Microwatt on ECP5 with Yosys/nextpnr (one core) and document it, then multi-core on a large FPGA;
* a cocotb/Verilator test infrastructure;
* reuse LiteX/LiteEth/LitePCIe for Ethernet, DMA and I/O.

We want to stay close to upstream: any useful fix goes back to Microwatt, LiteX or FuseSoC. If our use of FuseSoC or our choices look clumsy, please say so.

Nothing is manufactured, volunteer project, no dates. Repository: https://github.com/EuroOpenPower/euroopenpower

### 3.3 Mesa (mesa-dev) and dri-devel

Plain text, no HTML, short lines. On dri-devel, prefer a precise technical question first (see [README](README.md)).

**Subject:** [RFC] Open graphics stack for a Vortex (RISC-V) GPU on a ppc64le host: looking for advice and contributors

Hello,

EuroOpenPower is a volunteer project designing a fully open computer: OpenPOWER CPU (ppc64le), separate GPU based on Vortex (RISC-V, Apache 2.0) with dedicated VRAM, no closed firmware anywhere. Nothing is manufactured yet; we work on the simulator.

Our study of today's Vortex stack found:
- Vulkan through vortexpipe (a Mesa fork), tested under SimX, with no published CTS results;
- OpenCL 1.2 through PoCL;
- no OpenGL, no DRM driver, no display controller, stack built for x86_64 only.

Our goals (ADR-016): conformant Vulkan and OpenCL, desktop OpenGL through Zink to start, then a native Gallium driver later; an upstreamable DRM/KMS driver, GPL-2.0 on the kernel side and MIT on the Mesa side.

We would value advice from Mesa and kernel developers on:
1. the right way to structure a DRM driver for a firmware-free GPU whose memory is visible in the CPU's address space;
2. what such a driver would need to be acceptable upstream one day;
3. pitfalls of Zink on a young Vulkan driver.

And of course any help is welcome: reproducing the CI, running the CTS, porting the stack to ppc64le. Detailed study:
https://github.com/EuroOpenPower/euroopenpower/blob/main/docs/studies/vortex-graphics-support.md

Thanks,
Xavier Bertaux

### 3.4 Hacker News

**Title** (a link to the repository, not "Show HN"): EuroOpenPower – A fully open computer: OpenPOWER CPU, Vortex GPU and audio DSP

**Author's first comment:**

> Hi HN. This is a long-term volunteer project I'm starting from France. The goal: a computer where everything can be published and audited, from the CPU RTL to the GPU driver, with no blobs and no microcontroller with a closed ROM.
>
> Nothing is manufactured. Today the repo contains architecture decisions (each with who decided and why) and feasibility studies, plus our forks of Microwatt and Vortex.
>
> Three reasons behind it: Europe talks about sovereignty, but its "sovereign" datacentres run on hardware and firmware it can't audit; GPU vendors are leaving consumers behind for AI; and we wanted an ISA with one common open standard (Power) rather than a patchwork of vendor extensions. We do use RISC-V for the GPU (Vortex) and the I/O core.
>
> The feasibility study is blunt: 3 GHz is out of reach with open PDKs; a first chip on IHP's open 130 nm would run at roughly 40-100 MHz. The path is FPGA, then an open-PDK test chip, then 22FDX, then an advanced node.
>
> We're looking for people in RTL, physical design, FPGA, Mesa/DRM and PCB, and above all analog/mixed-signal designers: there is no open, tapeout-ready memory PHY or SerDes, and that is our hard problem for the ASIC. Criticism is welcome.

### 3.5 Reddit

Read each subreddit's rules before posting (see [README](README.md)). One shared body, and an opening line adapted to each subreddit.

**Shared title:** We're starting EuroOpenPower, a fully open computer (OpenPOWER CPU, Vortex GPU, audio DSP), looking for volunteer contributors

**Opening lines:**
* **r/FPGA**: "Our first concrete step is Microwatt on ECP5 with the open toolchain, then the Vortex GPU on FPGA."
* **r/RISCV**: "RISC-V is at the heart of our GPU (Vortex) and our I/O chip (VexRiscv). For the main CPU we chose OpenPOWER; here's why, and we'd like your take."
* **r/hardware**: "A volunteer project that wants to build, in the long run, an open consumer GPU, while the big vendors turn to AI."
* **r/chipdesign**: "There is no open, tapeout-ready memory PHY or SerDes. We're looking for analog/mixed-signal designers to build one, starting with an LPDDR4X PHY."
* **r/opensource**, **r/linux_hardware**: "No blobs, no microcontroller with closed firmware: everything published under CERN-OHL-S and GPL."

**Shared body:**

> EuroOpenPower is a long-term, volunteer, open hardware project: a complete computer with no closed firmware anywhere.
>
> * **CPU:** OpenPOWER (Power ISA 3.1), 8 cores target, starting from Microwatt; no custom instructions.
> * **GPU:** separate chip based on Vortex, own VRAM; Vulkan, OpenCL, desktop OpenGL.
> * **Audio DSP:** dedicated chip, coprocessor spirit of the Amiga / Atari Falcon (architecture, not retro-gaming).
> * **Licences:** CERN-OHL-S-2.0 hardware, GPL firmware.
>
> **Why:** real European digital independence (hardware you can audit, not "sovereign" clouds on foreign machines); GPU vendors leaving consumers for AI; one common open ISA instead of vendor extensions.
>
> **Status, honestly:** nothing manufactured. Decisions and feasibility studies are written (FR/EN); no in-house RTL yet. No dates. Funding later through pre-orders (FPGA board first).
>
> **Most needed profile:** analog/mixed-signal designers for open memory PHYs and SerDes, which don't exist yet.
>
> **Good first items:** Microwatt on the open IHP 130 nm PDK; Microwatt on ECP5; cocotb/Verilator CI; Vortex CI and Vulkan CTS under SimX; firmware-free Wi-Fi (AR9271).
>
> https://github.com/EuroOpenPower/euroopenpower

### 3.6 LinkedIn (English)

I'm calling for volunteer engineers for EuroOpenPower.

Europe talks about digital sovereignty. But our "sovereign" datacentres run on machines designed elsewhere, with firmware nobody can audit. Meanwhile, the big graphics card makers are turning to AI and leaving consumers behind.

EuroOpenPower wants to design a fully open computer, from the processor to the drivers:
🔹 OpenPOWER CPU (Power ISA 3.1): one common, open, royalty-free standard, with no closed extensions
🔹 Open GPU based on Vortex, with its own memory
🔹 Dedicated audio DSP, in the spirit of the great coprocessor machines (SGI, Amiga, Atari Falcon)
🔹 No closed firmware; CERN-OHL-S and GPL licences
🔹 One platform from the workstation to the datacentre

To be honest: nothing is manufactured yet. We have laid down the architecture decisions and feasibility studies. It's a long-term volunteer project, funded later through pre-orders.

The rarest profile: analog and mixed-signal engineers (memory PHYs, SerDes). No open PHY of this kind exists yet, and it is the key to the ASIC.

We're also looking for RTL/VHDL, ASIC design, FPGA, PCB, firmware, Linux kernel, Mesa/Vulkan, DSP, verification, documentation and legal profiles. Even a few hours a month count.

👉 https://github.com/EuroOpenPower/euroopenpower

#OpenHardware #OpenPOWER #DigitalSovereignty #Semiconductors #FPGA #Linux

### 3.7 Generic mailing lists (plain text)

**Subject:** [ANN] EuroOpenPower: a fully open computer, call for volunteer contributors

Use the long text (section 1) as plain text, without emoji, ending with the first five work items and the repository link.

### 3.8 Analog design and open PDK communities

To reach analog and mixed-signal engineers, the project's rarest profile. Possible venues: open PDK communities (IHP SG13G2, SkyWater, GF180), the FOSSi community, r/chipdesign, and direct email to the European labs cited in the PHY study (ETH Zurich, RPTU Kaiserslautern, IHP). **[To verify]** each venue's rules before posting.

**Title:** Open memory PHY and SerDes for a fully open computer: looking for analog / mixed-signal designers

Hello,

EuroOpenPower is a long-term volunteer project to design a fully open computer: an OpenPOWER CPU (Microwatt base), a separate GPU based on Vortex with its own VRAM, and an audio DSP, with no closed firmware anywhere (ADR-011). Nothing is manufactured yet.

Our PHY study confirms what many of you already know: there is no open, tapeout-ready, silicon-proven memory PHY (DDR4/LPDDR4 and up) or SerDes. FPGAs cover our first phase, but the ASIC (first target GF 22FDX, test chips on IHP SG13G2) will need them. Licensed DDR PHYs usually depend on closed training firmware, which our rules exclude.

The proposed direction, not yet decided: a first open LPDDR4/LPDDR4X PHY, shared by the CPU RAM and the first-generation GPU VRAM, behind a DFI interface so it stays replaceable, with training done by our own free code; then a PCIe Gen3 SerDes for the NVMe SSD; starting with simple building blocks (DDR I/O, PLL/DLL, impedance calibration) on IHP shuttles. We would like to hear from people who have designed DDR/LPDDR PHYs, SerDes, PLL/DLLs or I/O:

1. Is an open LPDDR4X PHY realistic for a volunteer team working with a lab, and at which node?
2. What would you prototype first on an open PDK?
3. What are we underestimating?

Even a one-off opinion helps. Study (FR/EN): https://github.com/EuroOpenPower/euroopenpower/blob/main/docs/studies/open-phys.md

Xavier Bertaux

---

## 4. Very short version (social media, signature)

> EuroOpenPower: a 100% open computer, OpenPOWER CPU, Vortex GPU and audio DSP, with no closed firmware. For real European digital independence and a consumer GPU that won't disappear. Nothing is manufactured yet: we're looking for volunteers. https://github.com/EuroOpenPower/euroopenpower
