# Legal Notice & Licensing Architecture

**Project:** EuroOpenPower
**Steward / Foundation:** [Nom de votre Association / Fondation]  

## 1. Global Copyleft Governance (CERN-OHL-S v2)

This hardware architecture—including the multi-core OpenPOWER CPU subsystem, the autonomous 3D GPU subsystem, the isolated memory controllers, the motherboard schematics, and PCB layouts—is released as a unified work under the **CERN Open Hardware Licence Version 2 - Strongly Reciprocal (CERN-OHL-S-2.0)**.

Pursuant to the terms of the **CERN-OHL-S-2.0**:
* Any entity or individual distributing, manufacturing, or selling physical products (including FPGAs, ASICs, or printed circuit boards) or modified HDL/PCB designs derived from this repository **must release the complete corresponding source code and design files** under the exact same **CERN-OHL-S-2.0** license.
* Proprietary extensions, closed-source hardware modifications, or hardware-level DRM/locks are strictly incompatible with the distribution of this architecture.

---

## 2. Third-Party Upstream Components (CC-BY-4.0 and Apache-2.0 Attribution)

This project incorporates and extends foundational open-source hardware components originally published under the **Apache License, Version 2.0** or **CC-BY-4.0**. In compliance with Section 4 of the Apache-2.0 license and Section 3 of CC-BY-4.0, original copyright notices and attributions are preserved below, while all modifications, extensions, and the resulting integrated system are governed by **CERN-OHL-S-2.0**.

### A. CPU Core Base: Microwatt (see ADR-012)
* **Original Copyright:** © IBM Corp. 2019
* **Upstream License:** Creative Commons Attribution 4.0 International (CC-BY-4.0). Full text: [`LICENSES/CC-BY-4.0.txt`](LICENSES/CC-BY-4.0.txt). Rights to physically implement a Power ISA-compliant core come from the OpenPOWER Power ISA EULA.
* **Origin:** Microwatt repository (https://github.com/antonblanchard/microwatt), OpenPOWER Foundation project. Project fork: https://github.com/EuroOpenPower/microwatt, fetched via FuseSoC at a pinned commit (`fusesoc.conf`, see ADR-013); its files are not copied into this repository.
* **Planned modifications:** Power ISA 3.1 SFFS compliance, separate VMX/VSX vector unit, multi-core integration with coherent L2/L3 caches.

### A2. Reference for the future out-of-order core: IBM A2O Processor Core
* **Original Copyright:** © IBM Corp. 2020
* **Upstream License:** Apache License, Version 2.0, **as modified by IBM**: the patent licence of Section 3 extends to implementations in physical form (chips), and rights needed to implement the Power ISA are excluded from it and granted instead by the OpenPOWER Power ISA EULA (royalty-free, for Power-compliant implementations). Full texts: [`LICENSES/LicenseRef-IBM-A2-Apache-2.0-modified.txt`](LICENSES/LicenseRef-IBM-A2-Apache-2.0-modified.txt) and [`LICENSES/Apache-2.0.txt`](LICENSES/Apache-2.0.txt).
* **Origin:** OpenPOWER Foundation / IBM A2O Repository (https://github.com/OpenPOWERFoundation/a2o). Project fork: https://github.com/EuroOpenPower/a2o, fetched via FuseSoC at a pinned commit (`fusesoc.conf`, see ADR-013); its files are not copied into this repository. Its `LICENSE` file is identical to `LICENSES/LicenseRef-IBM-A2-Apache-2.0-modified.txt` (checked at commit `d8d9fb6`).
* **Status:** not an active core (ADR-012). Reference for evolving Microwatt towards out-of-order execution (or for the out-of-order core designed in parallel), and source of possible optimisations for Microwatt (branch prediction, caches, etc.); any A2O-derived file keeps this attribution.

### B. GPU Core Base: Vortex GPGPU / 3D Graphics Processor
* **Original Copyright:** Copyright Georgia Tech Research Corporation
* **Upstream License:** Apache License, Version 2.0 (unmodified). Full text: [`LICENSES/Apache-2.0.txt`](LICENSES/Apache-2.0.txt).
* **Origin:** Vortex GPGPU Repository (https://github.com/vortexgpgpu/vortex). Project fork: https://github.com/EuroOpenPower/vortex, fetched via FuseSoC at a pinned commit (`fusesoc.conf`, see ADR-013); its files are not copied into this repository. Upstream ships no `NOTICE` file (checked at commit `672886f`).
* **Third-party submodules of Vortex** (`third_party/`: cvfpu, HardFloat, Berkeley SoftFloat, Ramulator 2, cocogfx) have their own licences, inventoried in `docs/studies/vortex-dependency-licences.md`; they must be listed here before any of them is used in the design. That study also flags ARM proprietary files present in Vortex (`hw/syn/libs/cln28hp*`), which the project must not use.
* **Modifications by [Nom de votre Fondation]:** Dedicated 3D rasterization pipeline optimizations, removal of non-graphics AI/Tensor blocks, dedicated VRAM controller adaptation, and autonomous command ring-buffer interface (licensed under `Apache-2.0 AND CERN-OHL-S-2.0`).

### B2. Audio DSP Base: PULPissimo (see ADR-017)
* **Original Copyright:** ETH Zurich and University of Bologna
* **Upstream License:** SolderPad Hardware License v0.51 (based on Apache 2.0). Full text: [`LICENSES/SHL-0.51.txt`](LICENSES/SHL-0.51.txt).
* **Origin:** PULPissimo (https://github.com/pulp-platform/pulpissimo). Project fork: https://github.com/EuroOpenPower/pulpissimo, fetched via FuseSoC at a pinned commit (`fusesoc.conf`, see ADR-013); its files are not copied into this repository.
* **Dependencies:** about 40 IP blocks (CV32E40P core, FPnew, uDMA peripherals, AXI, common_cells, etc.) fetched by the **Bender** tool at the commits pinned in PULPissimo's `Bender.lock`; their licences (mostly Solderpad 0.51 or Apache 2.0) are to be inventoried before use. The optional "proprietary verification IPs" (commercial SPI/I2C/I2S models, `target/sim/vip/`) must not be used.

### C. Reference: IBM A2I Processor Core
* **Original Copyright:** © IBM Corp. 2020
* **Upstream License:** same IBM-modified Apache License 2.0 as A2O (identical licence file upstream).
* **Origin:** https://github.com/OpenPOWERFoundation/a2i
* **Status:** reference only; include this entry's attribution if any A2I-derived code is added to the repository.

### Rules for Apache-2.0 material
* Files derived from Microwatt, A2O, A2I, Vortex or PULP **keep their original copyright and licence notices** (CC-BY-4.0, Apache-2.0 or SHL-0.51), and the upstream `NOTICE` content, if any, must be carried over (Apache-2.0, Section 4).
* New contributions follow the project licences (see `docs/decisions/` ADR-009, accepted on 2026-12-05, and the `LICENSE` file).
* Compatibility of Apache-2.0 (and IBM's modified version) with CERN-OHL-S-2.0 and GPL-3.0 is analysed in ADR-009 and must be confirmed legally.

---

## 3. Software & Firmware Licensing

* **Low-Level Firmware, Bootloaders, and Hardware Initialization:** Licensed under the **GNU General Public License v3.0 or later (`GPL-3.0-or-later`)**, including anti-tivoization provisions ensuring user freedom to modify and reinstall firmware on physical hardware.
* **Linux Kernel & Mesa/Vulkan Drivers:** Licensed under their respective upstream open-source licenses (`GPL-2.0-only` for Linux kernel modules, `MIT` for Mesa 3D graphics drivers) to ensure seamless upstream integration.

---

## 4. Trademark & Architectural Compliance Policy

The names **"EuroOpenPower"**, **"Euro Open Power"**, and associated logos are registered trademarks of **[Nom de votre Fondation]**. 

While the CERN-OHL-S-2.0 license grants you the freedom to modify and manufacture derivatives of these designs, **you are strictly prohibited from using the official project trademarks or claiming architectural compatibility** if your implementation deviates from the official Technical Architecture Committee specifications or incorporates proprietary extensions.

