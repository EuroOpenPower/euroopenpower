# ADR-011: No Controller With Closed ROM or Firmware on the Board

* **Date:** 2026-12-05
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the 2026-12-05 discussions
* **Discussion:** 2026-12-05 design discussions
* **Links:** Applies ADR-008; complements ADR-007 (Ethernet) and the list of tolerated closed components proposed in ADR-009; consistent with ADR-010 (open RISC-V accepted outside the CPU).

## 1. Context and Problem Statement
Many motherboards use off-the-shelf controllers or microcontrollers (I/O, power management, board management controller, etc.) whose ROM or firmware is closed: nobody really knows what they run. This contradicts the project's mission (no backdoors, see the index).

## 2. Considered Options
* **Option A:** accept off-the-shelf closed-firmware microcontrollers for auxiliary functions.
* **Option B:** forbid any controller with closed ROM or firmware; implement those functions with an open core and free firmware.

## 3. Decision
**Option B.**
* No controller or microcontroller with closed ROM or firmware on the board.
* Only **firmware-free** components are tolerated (e.g. PHY, DRAM), per the explicit list proposed in ADR-009.
* Control functions (I/O, board management, etc.) run on an **embedded open core**, e.g. RISC-V (as accepted for the GPU in ADR-010) or OpenPOWER, running **free firmware** (GPL v3 per ADR-009).

### Exception: storage drives (NVMe SSD, and any drive)
Accepted by Xavier Bertaux on 2026-12-05: no firmware-free SSD exists, and designing the project's own SSD would bring excessive manufacturing costs. The SSD is therefore tolerated, under these conditions:
* it is **not soldered** on the board: it is a removable component chosen by the user (e.g. M.2 slot);
* **proposed containment measures (to be decided):** an IOMMU restricting the SSD's DMA access to memory, and full-disk encryption by the CPU, so the SSD firmware only ever sees encrypted data;
* **scope:** the exception covers any drive, since a SATA drive (SSD or hard disk) also has a closed-ROM controller. SATA is **not planned** for now, unless RAID is needed. In that case RAID would preferably be done in software (e.g. mdadm or ZFS on Linux, across several NVMe SSDs), **without a hardware RAID controller**, which would itself be a closed-firmware controller forbidden by this ADR;
* **long-term path:** an open SSD, drawing on research projects such as OpenSSD (Cosmos+, FPGA-based).

## 4. Rejected Alternatives and Why
* **Off-the-shelf closed-firmware microcontrollers:** impossible to audit; a backdoor or hidden flaw would stay invisible.

## 5. Rationale and Consequences
* **Pros:** all code running on the board is auditable.
* **Trade-offs / Constraints:** more design work (core and firmware to integrate and maintain). Some existing choices must be reviewed in light of this rule (see below).

## 6. Open Uncertainties
* **Control core:** not chosen. VexRiscv or a small OpenPOWER core such as Microwatt are possible candidates, to be compared.
* **Hidden ROMs:** many chips contain a boot ROM or undocumented internal configuration even when their main firmware is free. Example: the Atheros Wi-Fi chips under study (AR9271, AR7010) have free firmware (open-ath9k-htc), but whether they also contain a closed internal ROM must be checked. Every component on the tolerated list must be checked for this.
* **Other components to examine:** power-management ICs (PMIC, internal configuration), USB controllers, Bluetooth chips.
* **IOMMU:** check that the chosen CPU core (A2O) and the SoC's PCIe controller can provide an IOMMU; otherwise it must be designed.
