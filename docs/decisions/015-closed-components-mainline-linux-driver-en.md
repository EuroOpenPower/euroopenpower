# ADR-015: Every tolerated closed component must have a driver in the mainline Linux kernel

* **Date:** 2026-12-05
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from his message of 2026-12-05
* **Links:** complements ADR-011 (no closed-firmware controller, exception for drives), making its proposed IOMMU confinement mandatory, and ADR-014 (expansion ports; M.2 Wi-Fi outside the rule); software target `powerpc64le-linux-gnu` (`CLAUDE.md`).

## 1. Context and problem
The project aims for compatibility with standard Linux distributions: users must be able to install a mainstream distribution without adding drivers by hand. Some closed components remain tolerated: SSDs (ADR-011 exception) and possibly an M.2 Wi-Fi module (outside the ADR-014 rule). A component whose driver lives outside the kernel breaks that compatibility: it must be rebuilt at each kernel update, and it is often abandoned or unavailable for `ppc64le`.

## 2. Options considered
* **Option A:** accept any tolerated component, whatever the state of its driver (vendor driver, out-of-tree, binary).
* **Option B:** accept a tolerated closed component only if its driver is in the official (mainline) Linux kernel.

## 3. Decision
**Option B.**
* Every tolerated closed component on the board or in its connectors (NVMe SSD, M.2 Wi-Fi module, etc.) must be supported by a **driver in the official Linux kernel** (kernel.org mainline tree).
* No **out-of-tree** driver (DKMS module, separately installed vendor driver) and no **binary** driver is accepted.
* The driver must work on **`ppc64le`**, the project's target, not only on x86 or ARM.
* **Firmware loaded by the driver** (accepted by Xavier Bertaux on 2026-12-05): if closed, it must be **redistributable and present in the `linux-firmware` repository**, so distributions ship it without manual steps.
* **Condition:** every closed-firmware component is **confined by the IOMMU**, which blocks its unauthorised memory accesses (DMA limited to the areas the system assigns to it).
* **Preference for free firmware:** if free firmware exists when the board ships (for example from reverse engineering), it is preferred over the closed firmware.

## 4. Rejected alternatives and why
* **Option A:** it breaks compatibility with distributions, creates a dependency on the vendor's goodwill and adds code not reviewed by the kernel community.

## 5. Rationale and consequences
* **Benefits:** standard distributions work out of the box; the driver is reviewed, maintained and tracked by the kernel community; it stays available even if the vendor drops the product.
* **Constraints:** fewer usable modules. NVMe SSDs are not an issue: they all use the kernel's standard `nvme` driver. For M.2 Wi-Fi, the choice is limited to chips with a mainline driver (for example MediaTek's `mt76` family or Qualcomm's `ath12k`, to be checked model by model), and they must be tested on `ppc64le`.

## 6. Uncertainties / to verify
* **IOMMU:** confinement requires a CPU-side IOMMU; its design in the SoC is not done yet (see also the ADR-011 SSD exception).
* **Real-world operation on `ppc64le`:** a mainline driver can build on `ppc64le` without ever having been tested there (possible endianness or DMA issues). Each selected component must be tested, for example on a Talos II or Blackbird machine.
