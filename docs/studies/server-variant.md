# Server variant for European datacentres (exploratory study)

> **Study document, not a decision.** Exploratory study requested by Xavier Bertaux on 5 December 2026 ("to see"): could the same architecture serve European datacentres, and what would it take? No ADR follows from it. The project's decisions are in [`docs/decisions/`](../decisions/README.md); where they differ, the ADRs prevail.
>
> Written by Claude (AI assistant) for Xavier Bertaux on 5 December 2026. Claims are marked **[Verified]** (source cited), **[Inferred]** (reasoning from the project's documents) or **[To verify]** (general knowledge or unsourced order of magnitude). *Version française : [declinaison-serveur.md](declinaison-serveur.md).*

## 1. Summary and verdict

**Yes, partly, and it fits the mission.** The main benefit, stressed by Xavier Bertaux, is **consistency between personal machines and datacentres**: same ISA, same boot chain, same firmware, same drivers and same openness rules. Software audited once is audited for both ranges.

- **What can be strictly shared**: the ISA (Power ISA 3.1, no extensions, ADR-004), the boot chain (skiboot, petitboot), the IOMMU model (ADR-015), the open I/O core and its firmware, the open Ethernet MAC (ADR-007), the firmware policy (ADR-011, ADR-015), the licences (ADR-009), the verification flow and the `ppc64le` Linux distribution.
- **More cores do not necessarily need a finer process node**: it is mostly more silicon area. The **chiplet** route (several small core dies in one package) would let the project stay on an accessible European process and use the same core die in both ranges (section 4.2).
- **What must differ**: the number and type of cores (the out-of-order core is essential), hypervisor mode, large amounts of ECC memory, 25 to 100 Gbit/s networking, an open baseboard management controller (BMC), rack form factor and redundant power supplies. The graphics GPU, the audio DSP and the DisplayPort output go away.
- **The blocker is not server-specific**: it is the same as for the consumer board. Until the core implements VMX/VSX vector support and the ISA level the distributions require, neither range will run a standard distribution without rebuilding it. Solving this once benefits both.
- **The first realistic outlet is not the general-purpose server** but datacentre **trust appliances**: open BMC, root of trust, key server, DNS, logging, cold storage. They need little performance and a lot of auditability, which is exactly the project's strength. **[Inferred]**

## 2. Why it fits the mission

**[Inferred]** The project's mission is real European digital sovereignty, as opposed to "sovereign" datacentres built on non-EU machines and services. An open personal board solves only part of the problem: citizens' and administrations' data live in datacentres.

- **The foundations come from servers.** The Power ISA comes from IBM's server world; skiboot (OPAL firmware) and petitboot were written for POWER8 and POWER9 servers; the TCE-table IOMMU model is the POWER server one. **[Verified from the project's documents]**
- **The auditability requirement is stronger in datacentres.** A BMC with closed firmware has full access to the machine, network included. Removing this black box is exactly what a sovereign datacentre should demand. **[Inferred]**
- **One software base for two markets** widens the reviewing community: server security fixes benefit the workstation, and vice versa. **[Inferred]**

## 3. Proposed principle: one platform, two ranges

**[Inferred]** The principle is to define **shared contracts** (ISA, boot, IOMMU, internal interfaces, firmware) and let only the chips and the board differ.

| Element | Shared by both ranges | Different | Note |
| :-- | :-- | :-- | :-- |
| Strict Power ISA 3.1 (ADR-004) | ✔ | | Same `ppc64le` binary on both ranges |
| skiboot + petitboot boot | ✔ | | The server adds network boot and BMC control |
| Verified boot, signing keys | ✔ | | Same root of trust, same signing tools |
| Mandatory IOMMU (ADR-015) | ✔ | | Even more critical in servers (virtual machines) |
| I/O chip, open RISC-V core and free firmware | ✔ (same RTL) | size | The server needs more NVMe and network links |
| Open Ethernet MAC (ADR-007) | ✔ (same family) | speed | 1 Gbit/s consumer, 25 to 100 Gbit/s server |
| Firmware policy (ADR-011, ADR-015) | ✔ | | Same rule; same exceptions (SSDs) |
| Licences (ADR-009) | ✔ | | |
| Verification flow (cocotb, Verilator) | ✔ | | |
| CPU core | same ISA | ✔ | Microwatt is enough for the first board, not for a server |
| Hypervisor mode | | ✔ | Optional for consumers, mandatory for servers |
| Memory | | ✔ | Server: ECC, several hundred GB |
| Memory map (`docs/memory-map.md`) | principle | ✔ | Fast RAM capped at 16 GB in the current map; a server needs another map |
| Vortex GPU, DSP, DisplayPort, audio | | ✔ | Absent from the server (a Vortex compute accelerator remains an option) |
| BMC | | ✔ | Essential for servers, optional for consumers |
| Form factor, power, cooling | | ✔ | 19-inch or OCP rack, redundant power supplies |

**Practical consequence for current work**: every internal interface (inter-chip link, IOMMU, interrupt controller, cache coherence protocol) should be designed now to **scale** (more cores, more memory, several chips), even if the consumer board only uses part of it. This is the main cost of consistency, and it is small if taken into account early. **[Inferred]**

## 4. Gaps, block by block

### 4.1 CPU

- **Per-core performance.** Microwatt is an in-order core without vector support, around 100 MHz on FPGA (see the [CPU study](cpu-feasibility-study.md)). A server needs the out-of-order core planned by ADR-012, at several GHz, on an advanced node. **[Verified from the CPU study]**
- **Core count.** Current servers have 32 to more than 100 cores per chip. A first open generation could aim at **16 to 32 cores**, which requires P-Mesh/OpenPiton to hold that scale. **[To verify]** OpenPiton was designed for hundreds of cores, but its integration with Microwatt has not been done.
- **SMT (several hardware threads per core).** Useful in servers, but a known source of side-channel leaks. **Proposal**: do not implement it in the first generation, for security reasons. **[Inferred]**
- **Hypervisor mode.** The Power ISA defines a hypervisor state (MSR[HV] bit, HSRR registers, logical partitioning LPAR) and radix mode with nested translation. KVM on POWER (KVM-HV) needs it. The CPU study says Microwatt's MMU works **without hypervisor**; no recent announcement to the contrary was found. **[To verify]** This is the main functional addition on the core side. It stays within the approved ISA, so it is compatible with ADR-004.
- **Multi-socket.** To be left out of the first generation: coherence between chips is a large undertaking. A single-chip ("1 socket") server covers most light virtualisation uses. **[Inferred]**
- **Confidential computing.** IBM defined a *Protected Execution Facility* (ultravisor) for POWER9/POWER10. **[To verify]**: its exact status in the published ISA 3.1 and the licence of the ultravisor software. An alternative is transparent memory encryption in the memory controller, which does not touch the ISA.

### 4.2 More cores: area, process node and chiplets

*Question from Xavier Bertaux (5 December 2026): do more cores mean an even finer process node?*

- **Not directly.** More cores means first of all **more silicon area** (plus more cache, memory links and power). A finer node fits more cores in the same area and allows higher clocks, but it is not required to have more of them. **[Inferred]**
- **What limits a single large chip in practice**: cost (a die's price grows faster than its area), **yield** (the larger the die, the more likely a defect makes it unusable), the maximum area that can be exposed at once (the reticle, about 800 mm² **[To verify]**) and the **heat** to remove. On an older node each core is larger and uses more power: 32 cores in 22 nm would make a much larger and hotter chip than in 5 nm. **[Inferred]**
- **The chiplet route.** Several small identical dies (for example 4 to 8 cores each) are assembled in one package and joined by a very short link. This is AMD's approach (EPYC) and, in another form, IBM's. **[To verify]** for each vendor's details. Benefits for the project: **[Inferred]**
  - **small dies** have much better yield and cheaper masks;
  - they can be made on an **accessible European node** (GF 22FDX in Dresden, or even IHP 130 nm for demonstrators);
  - the **same core die** can serve both ranges: 1 chiplet for the consumer board, 4 to 8 for the server. This is a strong lever for **consistency** between ranges;
  - the I/O chip can be a separate chiplet, reused as is.
- **Chiplet costs**: the die-to-die link adds latency and power, and advanced packaging (interposer, thin organic substrate) has a cost and needs a subcontractor, European if possible. **[To verify]**
- **Interconnect standard to evaluate**:
  - **UCIe** (Universal Chiplet Interconnect Express) is the industry's dominant standard. Its specification is published by a consortium; **[To verify]** the licence and patent terms for an open project under CERN-OHL-S (ADR-009).
  - **Bunch of Wires (BoW)**, from the Open Compute Project's ODSA group, is an open, simple specification designed for non-advanced nodes. **[To verify]** its current status.
  - **AIB** (Advanced Interface Bus), released as open source by Intel to the CHIPS Alliance. **[To verify]** its current activity.
  - The choice should follow the same rule as the ISA: an **open, shared standard**, with no in-house variant. **[Inferred]**
- **Order of magnitude to verify**: an 8-core chiplet of improved Microwatt-class cores in 22 nm, with its cache, would plausibly fit in a few tens of mm². **[To verify]** with a first synthesis on the target PDK.

### 4.3 Memory and reliability (RAS)

- **ECC mandatory** (DDR5 RDIMM). The memory controller can be open (LiteDRAM is a starting point on FPGA). **[To verify]** for ASIC.
- **Major blocker: the DDR5 PHY (analogue physical layer).** No proven open DDR4/DDR5 PHY for ASIC is known today. This blocker is shared with the consumer board. **[To verify]**
- **RAS features to plan**: error correction and reporting, memory scrubbing, retirement of faulty pages, an error log readable by the BMC. Linux already handles these mechanisms (EDAC). **[Inferred]**
- **Caution**: IBM POWER10 was criticised for closed firmware in its memory path (OMI buffer), which led Raptor Computing not to adopt it. **[To verify]** The project must keep an integrated memory controller without closed firmware.

### 4.4 25 to 100 Gbit/s networking

- **On the logic side, open designs exist**: [Corundum](https://github.com/corundum/corundum) is an open 10/25/100 Gbit/s FPGA NIC, with open MAC and PHY at 10 and 25 Gbit/s; 100 Gbit/s on AMD FPGAs, however, uses the vendor's CMAC block. **[Verified]** Licence to confirm. **[To verify]**
- **On the physical side, the blocker is the SerDes** (25 Gbit/s and faster serial transceiver). Open PDKs (130 to 180 nm) cannot reach these rates; an advanced node will be needed, with a SerDes designed by the project or an open IP that does not yet exist at that level. **[To verify]**
- **Commercial NICs**: almost all embed closed firmware, which ADR-011 forbids. The MAC must therefore stay in the project's chip, as for the consumer RJ45 (ADR-007). Optical modules (SFP28, QSFP28) often contain a small microcontroller: **to be decided** against ADR-011. **[Inferred]**

### 4.5 Baseboard management controller (BMC)

- **Existing base**: [LibreBMC](https://github.com/OpenPOWERFoundation/librebmc) (OpenPOWER Foundation) runs OpenBMC on a **Microwatt** core in an FPGA, on Antmicro's open DC-SCM module (OCP form factor), and booted an IBM AC922 server. It is a proof of concept, not a product. **[Verified]**
- **Consistency**: a Microwatt BMC keeps the same ISA throughout the machine. The choice between Microwatt (ISA consistency) and an open RISC-V core (like the I/O chip) is **to be decided** later. **[Inferred]**
- **Immediate value**: the BMC is the project's best first "datacentre" product. It needs little performance, it is feasible on FPGA right now, and it removes the most dangerous black box in a server. **[Inferred]**

### 4.6 Storage

- **NVMe** in U.2 or E3.S form, front-loaded, hot-swappable. SSDs keep closed firmware: ADR-011's exception and ADR-015's IOMMU confinement apply unchanged. **[Inferred]**
- **Host-side disk encryption** (the SSD only sees encrypted data), already proposed for the consumer board. **[Inferred]**

### 4.7 Expansion (ADR-014)

ADR-014 excludes PCIe expansion slots. For a server, having no expansion at all is defensible (a fixed, fully known machine), but it means networking and storage must be on the board. **Open question**: would an OCP NIC 3.0 slot reserved for the project's own cards be compatible with ADR-014? No proposal is made here. **[Inferred]**

### 4.8 Form factor, power, cooling

- **Form factor**: 19-inch rack (1U or 2U) or Open Rack (OCP). The OCP ecosystem is open and documented (DC-SCM, OCP NIC 3.0). **[To verify]** for exact versions.
- **Redundant power supplies** (CRPS or OCP form). They almost always contain a microcontroller with closed firmware (PMBus). **Conflict with ADR-011 to be decided**: either a documented, isolated exception (no access to the memory bus), or an open power supply designed by the project. **[Inferred]**

### 4.9 Security

- **Verified boot**: same chain for both ranges (signed skiboot, petitboot, kernel). **[Inferred]**
- **Hardware root of trust**: a commercial TPM chip has closed firmware. An open alternative is [OpenTitan](https://opentitan.org) (Apache 2.0). **[To verify]** its availability as a discrete chip. A root of trust integrated into the I/O chip is another option, shared by both ranges.
- **Memory encryption**: see 4.1.

## 5. `ppc64le` server software ecosystem

- **Distributions**: RHEL, SUSE, Ubuntu, Debian, Fedora, AlmaLinux and Rocky Linux all publish a `ppc64le` version. **[To verify]** for each recent release.
- **Required ISA level**: distributions require at least POWER8 or POWER9, with VMX/VSX, and RHEL 10 may require POWER10. **[To verify]** This is the blocker shared by both ranges mentioned in section 1. The CPU study already identified it (ISA 3.1 "Linux" compliancy subset).
- **Virtualisation**: KVM-HV and QEMU are in the official kernel and QEMU; libvirt and OpenStack support `ppc64le`. **[To verify]**
- **Containers**: Docker, Podman and Kubernetes run on `ppc64le`, and many official images are multi-architecture. Some common images exist only for x86 and ARM. **[To verify]**
- **Benefit of consistency**: a developer building on their EuroOpenPower workstation produces the same binary as the one running on the server. **[Inferred]**

## 6. Positioning

| Competitor | Strengths | Weaknesses with respect to the mission |
| :-- | :-- | :-- |
| IBM POWER10 / POWER11 | Very fast, same ISA, mature software | American, very expensive, closed design, closed firmware in some parts (POWER10) **[To verify]** |
| Raptor (Talos II, Blackbird, POWER9) | Fully open firmware | Ageing POWER9; American IBM chip **[To verify]** for the current offer |
| Ampere and ARM | Many cores, good efficiency | ARM licence, non-EU companies; Ampere bought by SoftBank **[To verify]** |
| SiPearl Rhea1 (EU) | European, high-performance computing (HPC) | Licensed ARM cores; availability announced for end of 2026 ([Tom's Hardware](https://www.tomshardware.com/pc-components/cpus/sipearls-long-awaited-rhea-cpu-finally-gets-in-the-lab-opening-the-door-for-europes-first-sovereign-hpc-cpu-availability-of-rhea1-is-scheduled-for-end-of-2026-sipearl-vp-says-following-long-development-process)) **[Verified]** |
| x86 (Intel, AMD) | Market reference | American; management engines with closed firmware (Intel ME, AMD PSP) |

**[Inferred]** The project will not compete with these chips on performance for a long time. Its niche is **end-to-end auditability**: no black box from the BMC to the kernel, public design, European governance. This appeals to public administrations, healthcare, civil defence and critical infrastructure operators, even at modest performance.

## 7. Manufacturing in Europe

| Site | Node | Possible use | Status |
| :-- | :-- | :-- | :-- |
| IHP (Frankfurt (Oder)) | 130 nm, open SG13G2 PDK | Test chips, BMC, root of trust | Available **[Verified from the CPU study]** |
| GlobalFoundries Dresden | 22 nm FD-SOI (22FDX) | I/O chip, BMC, small server | Available, PDK under NDA **[To verify]** |
| STMicroelectronics Crolles | 28 nm FD-SOI | Same | **[To verify]** access for an open project |
| ESMC Dresden (TSMC, Bosch, Infineon, NXP) | 28 to 12 nm | First-generation server chip | Under construction since 2024 ([TSMC](https://pr.tsmc.com/english/news/3169)); production targeted around 2027 **[To verify]** |

**[Inferred]** No European foundry offers a node below 12 nm today. A competitive server chip (5 nm and below) would have to be made outside the EU; open, verifiable RTL reduces this risk but does not remove it. Chiplets (section 4.2) are the way to stay on European nodes longer.

## 8. What can be reused from the consumer board

- **Directly**: the core and I/O chip RTL, the IOMMU, the Ethernet MAC, the NVMe controller, skiboot, petitboot, the kernel and its drivers, the signing chain, the verification flow, the FPGA board as a development platform. **[Inferred]**
- **After adaptation**: the coherence protocol (more cores), the inter-chip link (more links), the memory map (more addresses), the memory controller (ECC added). **[Inferred]**
- **Not reused**: the graphics GPU, the audio DSP, DisplayPort, audio, Wi-Fi and Bluetooth. Vortex could come back later as a compute accelerator (OpenCL, ADR-016). **[Inferred]**

## 9. Order of magnitude and proposed steps

Amounts are **approximate** and must be rechecked before any decision. **[To verify]**

| Step | Content | Order of magnitude | Depends on |
| :-- | :-- | :-- | :-- |
| S0, shared contracts | Write "scalable" internal interfaces (coherence, inter-chip link, IOMMU, interrupts) | Volunteer work, no hardware cost | Current work |
| S1, open BMC | Take up LibreBMC (Microwatt + OpenBMC) on FPGA, first to manage the project's FPGA board | A few thousand euros of FPGA boards | Nothing: feasible now |
| S2, trust appliance | Small 1U server on the FPGA board or the first chip: keys, DNS, logs, cold storage | That of the FPGA board and the first chip | Project's FPGA board |
| S3, hypervisor | Add hypervisor state to the core (within the ISA), run KVM-HV | Several person-years | Out-of-order core or extended Microwatt |
| S4, general-purpose server | 16 to 32 out-of-order cores (for example 4 chiplets of 8 cores), VMX/VSX, ECC, 25-100 GbE, 22 to 12 nm node | Tens to hundreds of millions of euros (masks, physical IP, team) | S0 to S3, public funding or a consortium |

**[Inferred]** Steps S0 and S1 cost little, strengthen the consumer board and give the project a first "datacentre" showcase. S4 is only conceivable with partners (European programmes such as the Chips Act or EPI, laboratories, cloud operators) and solid governance (association, see open topics).

## 10. Uncertain points to verify

- Hypervisor mode support in Microwatt (absent according to the CPU study, to reconfirm).
- Minimum ISA level required by each recent server distribution (RHEL 10 in particular).
- Existence of an open DDR5 PHY and 25 Gbit/s SerDes usable in ASIC.
- Corundum's exact licence.
- Status of the *Protected Execution Facility* in the published ISA 3.1.
- Availability of OpenTitan as a discrete chip.
- How power supplies and optical modules are treated under ADR-011.
- Compatibility of an OCP NIC 3.0 slot with ADR-014.
- ESMC Dresden's production schedule.
- Choice and licence terms of the chiplet standard (UCIe, BoW, AIB); real area of an 8-core chiplet in 22 nm; advanced packaging subcontractor in Europe.

## Sources

- [LibreBMC, OpenPOWER Foundation (GitHub)](https://github.com/OpenPOWERFoundation/librebmc)
- [OpenPOWER Foundation, LibreBMC at the OCP Global Summit](https://www.linuxfoundation.org/press/openpower-foundation-to-showcase-librebmc-a-fully-open-source-power-based-bmc-at-ocp-global-summit)
- [Corundum, open 100 Gbit/s NIC (GitHub)](https://github.com/corundum/corundum)
- [Microwatt SMP support in Linux (linuxppc-dev, January 2025)](https://lists.ozlabs.org/pipermail/linuxppc-dev/2025-January/280925.html)
- [SiPearl Rhea1 (Tom's Hardware)](https://www.tomshardware.com/pc-components/cpus/sipearls-long-awaited-rhea-cpu-finally-gets-in-the-lab-opening-the-door-for-europes-first-sovereign-hpc-cpu-availability-of-rhea1-is-scheduled-for-end-of-2026-sipearl-vp-says-following-long-development-process)
- [ESMC breaks ground in Dresden (TSMC)](https://pr.tsmc.com/english/news/3169)
- [Linux distributions for Power10 and Power11 servers (IBM)](https://www.ibm.com/docs/en/SSNSJL/liaam/liaamdistros_p10.html)
- Project documents: [CPU study](cpu-feasibility-study.md), [board architecture](board-architecture.md), ADR-004, 007, 009, 011, 012, 014, 015, 016.
