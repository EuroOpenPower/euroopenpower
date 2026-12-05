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
* **Current exception:** M.2 slots reserved for NVMe SSDs, already allowed by ADR-011.
* The SOM connector (ADR-002) is not an expansion port: it holds the project's own CPU module (FPGA, then ASIC), not a third-party card.

## 4. Rejected alternatives and why
* **Option A:** every third-party card adds drivers to write, test and maintain, on an architecture (`ppc64le`) where many vendors ship nothing. Expansion cards also often carry closed firmware, which ADR-011 forbids.

## 5. Rationale and consequences
* **Benefits:** a fixed, fully known platform; a limited set of drivers that is easier to audit (no backdoor, in line with the sovereignty mission); a more stable system; fewer cases to test; a simpler, cheaper PCB.
* **Constraints:** users cannot add an off-the-shelf card (sound card, 10 Gbit/s network, accelerator). New needs go into a new board or SOM revision, decided in a new ADR.
* **To update:** the study `docs/studies/board-architecture.md` mentions a PCIe "expansion slot" for off-the-shelf peripherals; this ADR rules it out (study corrected along with this ADR).

## 6. Uncertainties / to verify
* **External ports (USB, DisplayPort, Ethernet):** they connect standard peripherals, not internal cards. This ADR does not limit them; that reading is to be confirmed by Xavier Bertaux.
* **Wi-Fi:** if Wi-Fi uses an M.2 module (see the board study), that connector would be a second kind of M.2 port. The free-firmware option (chip soldered on the board) avoids the question.
