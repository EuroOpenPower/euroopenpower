# ADR-014: No multitude of expansion ports, fixed hardware platform

* **Date:** 2026-12-05
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from his message of 2026-12-05
* **Links:** consistent with ADR-008 (openness over performance) and ADR-011 (no closed-firmware controller, exception for drives); ADR-002 (motherboard + SOM) still applies.

## 1. Context and problem
Today's PCs offer many expansion ports (PCIe slots, general-purpose M.2 slots, proprietary connectors). Each one lets users add a card that the system must then detect and drive. Xavier Bertaux wants to avoid this multitude of ports, in the spirit of Steve Jobs: the more expansion ports there are, the more variety of cards the system has to support.

## 2. Options considered
* **Option A:** a board open to expansion, with several PCIe slots and general-purpose M.2 slots.
* **Option B:** a fixed, fully known hardware platform, with as few expansion ports as possible.

## 3. Decision
**Option B.**
* No general-purpose expansion slot (no PCIe slot for off-the-shelf cards). The board's functions (GPU, DSP, audio, networking, I/O) are soldered and known in advance.
* **What the rule targets:** PCI/PCIe expansion slots, usually numerous on PC motherboards.
* **Outside this rule (clarified by Xavier Bertaux on 2026-12-05):** USB, DisplayPort and Ethernet ports, and M.2 Wi-Fi. M.2 slots for NVMe SSDs remain allowed (ADR-011).
* The SOM connector (ADR-002) is not an expansion port: it holds the project's own CPU module (FPGA, then ASIC), not a third-party card.

## 4. Rejected alternatives and why
* **Option A:** every third-party card adds drivers to write, test and maintain, on an architecture (`ppc64le`) where many vendors ship nothing. Expansion cards also often carry closed firmware, which ADR-011 forbids.

## 5. Rationale and consequences
* **Benefits:** a fixed, fully known platform; a limited set of drivers that is easier to audit (no backdoor, in line with the sovereignty mission); a more stable system; fewer cases to test; a simpler, cheaper PCB.
* **Constraints:** users cannot add an off-the-shelf card (sound card, 10 Gbit/s network, accelerator). New needs go into a new board or SOM revision, decided in a new ADR.
* **To update:** the study `docs/studies/board-architecture.md` mentions a PCIe "expansion slot" for off-the-shelf peripherals; this ADR rules it out (study corrected along with this ADR).

## 6. Uncertainties / to verify
* The Wi-Fi choice itself (M.2 module or soldered free-firmware chip) remains subject to ADR-011 and is an open topic; this ADR does not forbid it.
