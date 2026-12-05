# ADR-006: GPU and DSP as Separate Chips, Each With Dedicated Memory Accessible by the CPU

* **Date:** 2026-12-04
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the 2026-12-04 design discussions
* **Discussion:** 2026-12-04 design discussions; board architecture diagram: https://claude.ai/artifact/1fBMaE2Y5Vzd5m3Lrn1j3m
* **Links:** Refines ADR-001 (graphics and audio subsystems) and `docs/memory-map.md`.

## 1. Context and Problem Statement
ADR-001 sets a Vortex GPU with dedicated VRAM and an audio DSP with dedicated SRAM, without stating their physical partitioning: integrated in the CPU SoC, or distinct chips on the board.

Today's industry does the opposite: integrate everything on one die (iGPU, audio processing in the CPU). Xavier Bertaux's argument: even with quality-of-service (QoS) mechanisms on memory accesses, an 8-core CPU saturated by a `make -j16` kernel build inevitably degrades an iGPU or audio processing that share its resources (caches, memory bandwidth, thermal and power budget). Separate processors, each dedicated to its task with its own memory, isolate these workloads.

This choice deliberately follows the spirit of early personal and workstation computers (Silicon Graphics workstations, Commodore Amiga, Atari, Acorn Archimedes), built around specialised coprocessors, transposed to today's hardware. This lineage is **purely architectural**: the project is not about retro-gaming or retro-computing.

## 2. Considered Options
* **Option A:** GPU and DSP integrated on the same die as the CPU.
* **Option B:** GPU and DSP as separate chips soldered on the motherboard, each with its own memory.

## 3. Decision
**Option B.**
* **GPU:** separate chip soldered on the board, with dedicated VRAM. The CPU can access the VRAM, but the GPU has priority on its memory.
* **DSP:** separate chip soldered on the board, with a small dedicated memory, also accessible by the CPU.
* General rule: the chip that owns a memory has priority on it.

## 4. Rejected Alternatives and Why
* **Single die:** larger, riskier tapeout; loses the isolation that guarantees audio/video determinism under heavy CPU load (a manifesto goal).

## 5. Rationale and Consequences
* **Pros:** physical isolation of memory domains (consistent with `CONTRIBUTING.md`); each chip can be designed, validated and taped out separately.
* **Trade-offs / Constraints:** an inter-chip link is needed for CPU access to GPU and DSP memories, adding latency compared to on-die integration.

## 6. Open Uncertainties
* The physical link between CPU and GPU / DSP is **not chosen** (the architecture diagram suggests PCIe, not validated). `docs/memory-map.md` currently shows VRAM on TileLink and audio memory on Wishbone: to be revised once the link is chosen.
* VRAM and DSP memory sizes stay as in ADR-001 / `memory-map.md` until an ADR changes them.
