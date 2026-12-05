# ADR-005: ASIC as the Final Target, FPGA for Pre-Tapeout Validation

* **Date:** 2026-12-04
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the 2026-12-04 design discussions
* **Discussion:** 2026-12-04 design discussions; CPU feasibility study: https://claude.ai/artifact/WeJjJ5wU88MpjQdrsPQVHk
* **Links:** Consistent with ADR-002 (SOM v1 FPGA, then SOM v2 ASIC).

## 1. Context and Problem Statement
An open SoC can stay on FPGA or aim for a fabricated chip. The project's performance goals (8 cores, 3 GHz) are out of reach for an FPGA.

## 2. Considered Options
* **Option A:** FPGA as the final product.
* **Option B:** ASIC as the final product, FPGA for validation only.

## 3. Decision
**Option B.** The target is a real fabricated chip (ASIC). The FPGA is used to validate the design before final tapeout.

## 4. Rejected Alternatives and Why
* **FPGA as final product:** far lower clock and density than the target, high unit cost, and synthesis often tied to FPGA vendors' proprietary tools.

## 5. Rationale and Consequences
* **Pros:** makes the performance target reachable in the long run and yields a fully auditable chip.
* **Trade-offs / Constraints:** RTL must remain ASIC-synthesizable (no FPGA-specific primitives in the core design, or isolated behind an abstraction layer). Every block goes through simulation, then FPGA, before tapeout. Tapeout cost requires the pre-order model of ADR-002.

## 6. Open Uncertainties
Process node, foundry and PDK (ideally open) are not chosen. Reaching 3 GHz depends heavily on the node: this target is not validated.
