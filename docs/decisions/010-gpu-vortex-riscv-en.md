# ADR-010: Vortex-Based GPU (RISC-V Cores) for Now

* **Date:** 2026-12-05
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the 2026-12-05 discussions
* **Discussion:** 2026-12-05 design discussions
* **Links:** Refines ADR-001 (Vortex GPU) and ADR-006 (GPU as a separate chip); read with ADR-003, ADR-004 and ADR-009.

## 1. Context and Problem Statement
The GPU chosen in ADR-001 is Vortex (https://github.com/vortexgpgpu/vortex, Apache 2.0 licence). Its cores execute the **RISC-V** instruction set (RV32/RV64), whereas the project chose OpenPOWER for the CPU (ADR-003) because of RISC-V's drift towards closed or paid extensions. The project must state whether this is acceptable for the GPU.

## 2. Considered Options
* **Option A:** keep Vortex, RISC-V cores.
* **Option B:** find or design an open GPU on another base (e.g. OpenPOWER).

## 3. Decision
**Option A, for now.** The GPU stays based on Vortex, because it relies entirely on free/open components: nothing closed.
* **No proprietary or paid RISC-V extension** will be used in the GPU.
* The choice is **reversible**: a new ADR may supersede it if a better open base appears or if Vortex drifts.

## 4. Rejected Alternatives and Why
* **Another GPU base:** no equally mature open alternative is known today; designing one would delay the project considerably.

## 5. Rationale and Consequences
* **Pros:** existing open base with an open software stack (OpenCL, Vulkan / Mesa work); ADR-006 makes the GPU a separate chip, so its internal ISA is not visible to CPU software, which goes through drivers.
* **Trade-offs / Constraints:** the project maintains two ISAs (OpenPOWER for the CPU, RISC-V for the GPU) and two toolchains. OpenPOWER patents (see ADR-009) do not cover the GPU: only the project's licence protects its openness.

## 6. Open Uncertainties
* Vortex adds its own GPU instructions (thread and warp control) in RISC-V's custom-extension opcode space. They are **open** (published with Vortex) but **non-standard**: confirm they carry no closed or paid conditions.
* The Apache 2.0 (Vortex) + CERN-OHL-S-2.0 combination is still to be confirmed (see ADR-009).
