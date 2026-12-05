# ADR-017: Audio DSP based on PULP (RISC-V with open Xpulp extensions)

* **Date:** 2026-12-05
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the discussions of 2026-12-05
* **Links:** refines ADR-006 (DSP as a separate chip with dedicated memory); consistent with ADR-010 (open RISC-V accepted outside the main CPU), ADR-003 and ADR-004 (which only concern the main CPU), ADR-009 (licences) and ADR-011.

## 1. Context and problem
The project wants a dedicated audio DSP in the spirit of the Atari Falcon's DSP56001: a specialised coprocessor with its own memory, linked to the sound output and to the GPU. The board study recommended a **clean-room DSP56300-compatible core**. However, no open hardware core compatible with the DSP56000/56300 exists: only software emulators. That core would have to be designed from scratch.

## 2. Options considered
* **Option A:** clean-room DSP56300-compatible core.
* **Option B:** base the DSP on **PULP** (*Parallel Ultra-Low Power*, ETH Zurich and University of Bologna): RISC-V cores of the CV32E40P (RI5CY) family with the open **Xpulp** DSP extensions, grouped in a multi-core cluster.
* **Option C:** process audio on the Vortex GPU, with no DSP chip.

## 3. Decision
**Option B.**
* The audio DSP reuses the PULP platform: CV32E40P cores with the Xpulp extensions (hardware loops, post-increment loads and stores, multiply-accumulate, 8- and 16-bit SIMD, bit manipulation), and a multi-core cluster with shared memory if the load requires it.
* "Don't reinvent the wheel" (Xavier Bertaux): reuse an open base, proven and already taped out, instead of writing a DSP from scratch.
* **Clarification by Xavier Bertaux:** his reservation about RISC-V (ADR-003) concerns RISC-V as the **main processor platform**, and its closed, paid extensions. It does not concern open and free extensions such as Xpulp, published under a free licence.
* The DSP56001 and Falcon heritage is **architectural**, not software: a coprocessor dedicated to audio, with its own memory and a direct link to the GPU. Compatibility with DSP56k assembly code is not a goal.

**Implementation (2026-12-05):** Xavier Bertaux created the fork https://github.com/EuroOpenPower/pulpissimo. It is declared in `fusesoc.conf` (ADR-013), pinned to commit `bfc3d9a1ef72443464509a22d948f0a6f5b65b4c`. The roughly 40 blocks PULPissimo depends on (including the CV32E40P core) are fetched by the **Bender** tool, at the commits pinned in its `Bender.lock` (see `rtl/dsp_audio/README.md`).

## 4. Rejected alternatives and why
* **Option A:** the whole core, its tools (assembler, compiler, debugger) and its verification would have to be written. Legal points (name, Motorola/NXP documentation) remain unclear. The only gain would be reusing old DSP56k code, which is not a goal.
* **Option C:** audio latency would become less predictable, and audio would depend on the graphics load. This goes against the idea of a dedicated audio coprocessor.

## 5. Rationale and consequences
* **Benefits:** an open base under the Solderpad 0.51 licence (derived from Apache 2.0), maintained by ETH Zurich and the OpenHW Group, already taped out; free tools (GCC and LLVM, with support for the CORE-V extensions); an open FPU available (FPnew, already present in Vortex).
* **Constraints:** the DSP uses a different ISA from the CPU (RISC-V rather than OpenPOWER), hence one more toolchain to maintain, as for the GPU (ADR-010). The DSP runs free firmware (GPL v3, ADR-009).
* **To update:** the board study (FR and EN), which recommended a DSP56300 core; the READMEs, which announced a Microwatt core in the DSP; the task table of the call for contributors (task 16) — done with this ADR.

## 6. Uncertainties / to verify
* **Support for the Xpulp / CORE-V extensions in mainline GCC and LLVM:** part of it is in recent releases, the rest in the OpenHW Group's CORE-V toolchains; to be checked extension by extension.
* **Exact choice:** CV32E40P core alone, PULPissimo platform (single core) or PULP cluster (several cores, shared memory), depending on the target audio load (5.1, effects, latency). To be sized.
* **Exact licences** of the selected PULP repositories (Solderpad 0.51 for hardware, Apache 2.0 for part of the software), to be inventoried as for Vortex.
