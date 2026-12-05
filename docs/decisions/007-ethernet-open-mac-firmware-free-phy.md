# ADR-007: RJ45 – Open Ethernet MAC On-Chip and Firmware-Free Gigabit PHY

* **Date:** 2026-12-04
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the 2026-12-04 design discussions
* **Discussion:** 2026-12-04 design discussions; board architecture diagram: https://claude.ai/artifact/1fBMaE2Y5Vzd5m3Lrn1j3m

## 1. Context and Problem Statement
The motherboard needs an RJ45 Ethernet port without any closed-firmware component.

## 2. Considered Options
* **Option A:** off-the-shelf complete Ethernet controller (often with binary firmware).
* **Option B:** open Ethernet MAC on-chip + off-the-shelf firmware-free gigabit PHY.

## 3. Decision
**Option B.**
* **MAC:** open core integrated in the SoC, candidates LiteEth or verilog-ethernet.
* **PHY:** off-the-shelf gigabit PHY that needs no firmware, candidates TI DP83867 or Microchip KSZ9031.

## 4. Rejected Alternatives and Why
* **Complete off-the-shelf controller:** firmware often closed, against the zero-blob rule.

## 5. Rationale and Consequences
* **Pros:** everything that runs code or holds high-level digital logic is open; the PHY is only a physical layer configured through registers.
* **Trade-offs / Constraints:** the PHY remains a closed commercial chip (like any analog part on the market). The final pick between the two MACs and two PHYs is still to be made.

## 6. Open Uncertainties
* Licences: LiteEth (BSD) and verilog-ethernet (MIT) to be confirmed and checked for compatibility with CERN-OHL-S-2.0 before integration.
* MAC–PHY interface (RGMII assumed), pinouts and timings: to be checked against the PHY datasheets.
* `docs/memory-map.md` has no register range for the Ethernet MAC yet: to be added by a dedicated ADR.
