# ADR-012: Microwatt as the CPU Base, Out-of-Order Core Designed in Parallel

* **Date:** 2026-12-05
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the 2026-12-05 discussions
* **Discussion:** 2026-12-05 design discussions; CPU study: [`docs/studies/cpu-feasibility-study.md`](../studies/cpu-feasibility-study.md)
* **Links:** **Supersedes point 1 of ADR-001** (IBM A2O as starting core); the rest of ADR-001 still stands. Complies with ADR-004 (strict ISA) and ADR-005 (ASIC, FPGA for validation); licensing per ADR-009.

## 1. Context and Problem Statement
ADR-001 chose IBM's A2O core (out-of-order) as the CPU base. The CPU study instead recommends Microwatt for the prototype and first chip. Xavier Bertaux was concerned about doing a whole body of work on an in-order core, then having to redo it all on an out-of-order core.

## 2. Considered Options
* **Option A:** start from A2O, as planned in ADR-001.
* **Option B:** start from Microwatt for the first chip, and design an out-of-order core in parallel behind the same interfaces.

## 3. Decision
**Option B.**
* **First chip: Microwatt** (CC-BY 4.0 licence, © IBM 2019).
* **To do in Microwatt:** first, full compliance with the **Power ISA 3.1 SFFS** subset (prefixed instructions and other 3.1 additions), then a **VMX/VSX vector unit designed as a separate, reusable block**.
* **Out-of-order core:** designed in parallel, behind **common interfaces** (bus, caches, interrupts, MMU, debug), drawing on A2O. It becomes relevant from about a 28 nm node; it will replace Microwatt without changing the rest of the SoC.

## 4. Rejected Alternatives and Why
* **A2O as base:** it implements Power ISA 2.07 Book III-E (embedded), not 3.x; it nearly fills a large FPGA with a single thread and does not boot Linux according to its repository. Estimate from the discussions: 18 to 36 months of work before booting Linux.

## 5. Rationale and Consequences
* **Pros:** the "redo everything" concern is limited. Per the estimate discussed, 60 to 70% of the effort lies outside the core (L2/L3 caches and coherence, interconnect, memory and I/O controllers, interrupts, IOMMU, firmware, drivers, verification) and will be reused as is with the future core. The vector unit, designed as a separate block, is reusable too. Microwatt already boots Linux, supports multi-core and has already been taped out.
* **Trade-offs / Constraints:** two cores to maintain for a while; the common-interface discipline must be held from the start. The first chip will stay low-frequency (see the CPU study).
* **To update:** mentions of A2O as the base in `README.md`, `README.fr.md`, `NOTICE.md`, `CONTRIBUTING.md` and `docs/memory-map.md` (done with this ADR). By Xavier Bertaux's decision (2026-12-05), the `rtl/cpu_a2o/` folder is renamed `rtl/cpu_openpower/` and the launch kit's `#cpu-openpower-a2o` channel becomes `#cpu-openpower`, names that fit both cores.

## 6. Open Uncertainties
* The "60 to 70%" and "18 to 36 months" figures are estimates from the discussions, not measured.
* **Microwatt's CC-BY 4.0 licence:** permissive with attribution. Creative Commons declares it one-way compatible with GPL v3; no official compatibility statement with CERN-OHL-S-2.0 was found, to be confirmed with ADR-009's other legal reservations. CC-BY contains no patent licence: ISA rights come from the Power ISA EULA (see ADR-009).
* The exact contents of the Power ISA 3.1 SFFS subset must be checked against the official text (see ADR-004).
