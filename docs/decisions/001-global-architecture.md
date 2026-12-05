# ADR-001: Global System Architecture (OpenPOWER 64-bit, Dedicated Coprocessors, and Shared Chip RAM)

* **Date:** 2026-12-04
* **Status:** Accepted; point 1 (IBM A2O starting core) superseded by ADR-012 (Microwatt)
* **Author(s):** Xavier Bertaux (@bertauxx72), project founder

## 1. Context and Problem Statement
Modern silicon development focuses on cloud AI servers, RISC-V faces growing vendor extension fragmentation, and monolithic PCs have lost real-time hardware determinism under heavy CPU load.

## 2. Decision
1. **Main CPU:** 64-bit Little-Endian (`ppc64le`) multi-core cluster based on **IBM A2O**, targeting **Power ISA 3.1 LCS** compliance (with VSX),  8 cores and 3 GHz in ASIC.
2. **Audio Subsystem (Dedicated DSP):** Isolated **Microwatt** core + hardware MAC/FFT accelerators + I2S/TDM/MIDI + **Dual-Port SRAM (*Audio Chip RAM*)**.
3. **Graphics Subsystem (On-Board GPU):** Open-source **Vortex** GPU (Mesa/Vulkan) with dedicated **Video Chip RAM (VRAM)**.
4. **Interconnects & Shared Memory:** Open **TileLink / Wishbone** buses with direct zero-copy CPU access governed by a hardware QoS arbiter.
