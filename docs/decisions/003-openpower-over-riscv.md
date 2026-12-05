# ADR-003: OpenPOWER Rather Than RISC-V as the CPU Instruction Set

* **Date:** 2026-12-04
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the 2026-12-04 design discussions
* **Discussion:** 2026-12-04 design discussions; CPU feasibility study: https://claude.ai/artifact/WeJjJ5wU88MpjQdrsPQVHk
* **Links:** Details the ISA rationale behind ADR-001.

## 1. Context and Problem Statement
The project needs an open, royalty-free instruction set architecture for the main CPU. The two credible open 64-bit candidates are RISC-V and OpenPOWER (Power ISA).

## 2. Considered Options
* **Option A: RISC-V (RV64GC and extensions).**
* **Option B: OpenPOWER (Power ISA 3.1, ppc64le).**

## 3. Decision
**Option B: OpenPOWER.**

## 4. Rejected Alternatives and Why
* **RISC-V:** the ecosystem is drifting towards vendor-specific extensions, some closed or paid, recreating mutually incompatible software silos.

## 5. Rationale and Consequences
* **Pros:** OpenPOWER enforces one common open standard, governed by the OpenPOWER Foundation; software written for the standard runs on every compliant implementation. Linux, GCC and LLVM already support `ppc64le`.
* **Trade-offs / Constraints:** the open OpenPOWER hardware ecosystem (cores, tools, contributors) is smaller than RISC-V's; more volunteers will need to be gathered.

## 6. Open Uncertainties
None about the choice itself. The starting core (A2O, per ADR-001) is a separate matter.
