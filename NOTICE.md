# Legal Notice & Licensing Architecture

**Project:** EuroOpenPower
**Steward / Foundation:** [Nom de votre Association / Fondation]  

## 1. Global Copyleft Governance (CERN-OHL-S v2)

This hardware architecture—including the multi-core OpenPOWER CPU subsystem, the autonomous 3D GPU subsystem, the isolated memory controllers, the motherboard schematics, and PCB layouts—is released as a unified work under the **CERN Open Hardware Licence Version 2 - Strongly Reciprocal (CERN-OHL-S-2.0)**.

Pursuant to the terms of the **CERN-OHL-S-2.0**:
* Any entity or individual distributing, manufacturing, or selling physical products (including FPGAs, ASICs, or printed circuit boards) or modified HDL/PCB designs derived from this repository **must release the complete corresponding source code and design files** under the exact same **CERN-OHL-S-2.0** license.
* Proprietary extensions, closed-source hardware modifications, or hardware-level DRM/locks are strictly incompatible with the distribution of this architecture.

---

## 2. Third-Party Upstream Components (Apache-2.0 Attribution)

This project incorporates and extends foundational open-source hardware components originally published under the **Apache License, Version 2.0**. In compliance with Section 4 of the Apache-2.0 license, original copyright notices and attributions are preserved below, while all modifications, extensions, and the resulting integrated system are governed by **CERN-OHL-S-2.0**.

### A. CPU Core Base: IBM A2O Processor Core
* **Original Copyright:** Copyright 2020 IBM Corporation
* **Upstream License:** Apache License, Version 2.0
* **Origin:** OpenPOWER Foundation / IBM A2O Repository
* **Modifications by [Nom de votre Fondation]:** Expansion to 8-core SMP configuration, coherent L2/L3 cache hierarchy, bus interfaces, and integration into the isolated memory domain architecture (licensed under `Apache-2.0 AND CERN-OHL-S-2.0`).

### B. GPU Core Base: Vortex GPGPU / 3D Graphics Processor
* **Original Copyright:** Copyright Georgia Tech Research Corporation
* **Upstream License:** Apache License, Version 2.0
* **Origin:** Vortex GPGPU Repository
* **Modifications by [Nom de votre Fondation]:** Dedicated 3D rasterization pipeline optimizations, removal of non-graphics AI/Tensor blocks, dedicated VRAM controller adaptation, and autonomous command ring-buffer interface (licensed under `Apache-2.0 AND CERN-OHL-S-2.0`).

---

## 3. Software & Firmware Licensing

* **Low-Level Firmware, Bootloaders, and Hardware Initialization:** Licensed under the **GNU General Public License v3.0 or later (`GPL-3.0-or-later`)**, including anti-tivoization provisions ensuring user freedom to modify and reinstall firmware on physical hardware.
* **Linux Kernel & Mesa/Vulkan Drivers:** Licensed under their respective upstream open-source licenses (`GPL-2.0-only` for Linux kernel modules, `MIT` for Mesa 3D graphics drivers) to ensure seamless upstream integration.

---

## 4. Trademark & Architectural Compliance Policy

The names **"EuroOpenPower"**, **"Euro Open Power"**, and associated logos are registered trademarks of **[Nom de votre Fondation]**. 

While the CERN-OHL-S-2.0 license grants you the freedom to modify and manufacture derivatives of these designs, **you are strictly prohibited from using the official project trademarks or claiming architectural compatibility** if your implementation deviates from the official Technical Architecture Committee specifications or incorporates proprietary extensions.

