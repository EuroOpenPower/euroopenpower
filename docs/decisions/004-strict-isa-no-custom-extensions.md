# ADR-004: Stay Strictly Within the Approved OpenPOWER ISA, No Custom Instructions

* **Date:** 2026-12-04
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the 2026-12-04 design discussions
* **Discussion:** 2026-12-04 design discussions; CPU feasibility study: https://claude.ai/artifact/WeJjJ5wU88MpjQdrsPQVHk
* **Links:** Complements ADR-001 and ADR-003.

## 1. Context and Problem Statement
The Power ISA reserves an opcode space for custom extensions (the "sandbox"). Some open projects use it to add their own instructions, e.g. Libre-SOC's SVP64. The project must state whether it allows such extensions.

## 2. Considered Options
* **Option A:** approved ISA only, no custom instructions.
* **Option B:** approved ISA + custom extensions in the sandbox space (e.g. SVP64).

## 3. Decision
**Option A.** The CPU implements only instructions from the Power ISA approved by the OpenPOWER Foundation. No custom instructions, no use of the sandbox space. Libre-SOC's SVP64 is therefore excluded unless and until it becomes part of the approved ISA.

## 4. Rejected Alternatives and Why
* **Custom / sandbox extensions:** they would reproduce exactly the fragmentation criticised in RISC-V (ADR-003) and break software compatibility with other OpenPOWER implementations.

## 5. Rationale and Consequences
* **Pros:** any standard `powerpc64le-linux-gnu` binary keeps working; no project-specific toolchain to maintain.
* **Trade-offs / Constraints:** acceleration needs (audio, graphics) go through the separate DSP and GPU, not new CPU instructions. An extension can only be adopted after it is officially part of the Power ISA, through a new ADR.

## 6. Open Uncertainties
The exact contents of the targeted compliancy subset (Power ISA 3.1 "LCS", with VSX per ADR-001) must be checked against the official Power ISA 3.1 text before freezing the core's scope.
