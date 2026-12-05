# Study: open memory PHYs and SerDes (DDR, VRAM, PCIe, chip-to-chip links)

> **Study document, not a decision.** This text gathers sourced facts, estimates and lines of work. The project's decisions are in [`docs/decisions/`](../decisions/README.md); where they differ, the ADRs prevail.
>
> *French version: [phy-ouverts.md](phy-ouverts.md).*
>
> **Study date: 5 December 2026.** Industry prices are almost never published: each figure is dated, its source given, and must be checked against a quote before any decision.

Legend used throughout:

- **[Verified]**: fact read in the cited source, on the stated date.
- **[Inferred]**: the author's estimate or reasoning from sources, without measurement on our own design.
- **[To verify]**: plausible but not confirmed by a source read for this study.

Requested by Xavier Bertaux on 5 December 2026, after this observation: *"we know of no open, manufacturable serial transceiver (SerDes) at 25 Gb/s or more. The same problem exists for DDR5 memory: does that mean we are stuck on this point? If so, it affects the GPU's VRAM."* Then: *"if we pick a chip in the board design, there's no way to change it afterwards"*, and on the cost of a licensed PHY: *"at worst if there's no firmware… but I recommend open if manageable."* Xavier then added: *"a board like the Radxa Orion O6 necessarily had a PHY; given how few boards they sell, I doubt they paid 1 to 2 M$ for it"*, *"at the start we're talking about 22 nm, very far from today's 5 or 7 nm"* and *"we'll still be stuck with the GPU"*.

**Priority of this study:** the **first chip in 22 nm (GF 22FDX, Dresden)** and **prototypes in 130 nm at IHP**. Finer nodes are covered as an outlook.

---

## 1. Summary

- **The project is not stuck, but this is the largest hole in the open ecosystem.** The ETH Zurich team (PULP), the most advanced in open chips, says so itself in 2026: off-die PHYs (DRAM, chip-to-chip links) are "currently the biggest hurdle" to openness, and open mixed-signal PHY IP is "rare". **[Verified]** ([Scheffler, CICC 2026](https://www.pulp-platform.org/docs/cicc2026/Paul_Scheffler_OpenChipletsCICC2026.pdf))
- **FPGA phase: no blocker.** FPGAs already contain the DDR I/Os and transceivers; LiteDRAM (open controller and PHY for FPGAs, DDR3/DDR4, with LPDDR4 added by Antmicro in 2021) works. **[Verified]** ([AB Open, 31 March 2021](https://abopen.com/news/antmicro-adds-an-lpddr4-phy-to-enjoy-digitals-litedram-releases-test-board/))
- **Manufactured chip: no open, silicon-proven PHY for DDR4/DDR5/LPDDR5, GDDR6, HBM, PCIe or SerDes ≥ 25 Gbit/s was found.** **[Verified by absence]** in the sources read; a deeper search remains useful.
- **Not all PHYs are equal.** The easiest to open are **parallel, source-synchronous** links (DDR, LPDDR, BoW-type chiplet links): no clock recovery, 2 to 8 Gbit/s per wire. The hardest are **clock-recovering SerDes** (PCIe, 25G+ Ethernet). **[Inferred]**
- **The client machine does not need 25 Gbit/s.** It needs DRAM, VRAM, PCIe for the NVMe SSD (PCIe Gen3 at 8 GT/s is enough for a first generation) and fast USB. 25 Gbit/s and above mostly concern the server variant. **[Inferred]**
- **A licensed PHY is expensive, and many contain firmware.** Orders of magnitude **at 22 nm**: 0.3 to 1 M$ for an LPDDR4/DDR4 PHY, 0.5 to 1.5 M$ for a PCIe Gen3 SerDes; much more at advanced nodes (up to 5 to 7 M$ for a fast SerDes below 10 nm, the only public figure) **[To verify, section 5]**. **Radxa paid nothing of the sort**: it buys a ready-made SoC (CIX P1, TSMC 6 nm) whose maker amortised the PHYs over large volumes (section 5.4). **Key point for Xavier's condition:** Synopsys states that **all** its DDR PHYs are trained by firmware running inside the PHY **[Verified]**; this firmware ships as a closed binary (e.g. NXP i.MX 8M chips) **[Verified for the existence of the binaries]**. Such a PHY would violate ADR-011.
- **The GPU is not stuck, but VRAM will limit the first generation.** The "LPDDR on a very wide bus" approach (like Apple's M Max and Ultra chips: 546 and 800 GB/s without GDDR) **[Verified]** avoids GDDR6 and shares the same PHY as the CPU's RAM. A large L2 cache in the GPU also reduces the bandwidth need: NVIDIA measures about 50% less VRAM traffic thanks to the large L2 of its RTX 40 cards **[Verified]** (section 6).
- **Recommendation (not decided):** aim for an **open LPDDR4/LPDDR4X PHY as the first open PHY**, shared by the CPU's RAM and the first-generation GPU's VRAM, in partnership with a European lab; make the PHY **replaceable** through the DFI interface and a separate I/O chiplet; accept a licensed PHY only as a last resort, **without firmware** and with training done by our own open code.

---

## 2. What a PHY is, and why it blocks

A controller (memory, PCIe, Ethernet) is **digital logic**: written in Verilog/VHDL, simulated and published like the rest of the RTL. The **PHY** is the physical layer: transmitters, receivers, phase-locked loops (PLL/DLL), delay lines, impedance calibration, equalisers. It is an **analogue or mixed-signal** circuit, hand-drawn for a given manufacturing process. **[Inferred]**

Three reasons explain why open PHYs barely exist:

1. **Tied to the process.** A PHY drawn for GF 22FDX cannot move to TSMC 16 nm without being redrawn. Advanced processes have PDKs under NDA, so the layout cannot be published. Only older processes have open PDKs: SkyWater 130 nm, GF 180 nm, IHP 130 nm, and recently ICSprout 55 nm. **[Verified]** ([Scheffler, CICC 2026](https://www.pulp-platform.org/docs/cicc2026/Paul_Scheffler_OpenChipletsCICC2026.pdf))
2. **Rare skills.** High-speed analogue design needs an experienced team and several fabrication rounds. **[Inferred]**
3. **Business model.** PHYs are the core business of Synopsys, Cadence, Rambus and the foundries. **[Inferred]**

---

## 3. State of open PHYs, by interface type

### 3.1 DRAM memory (DDR, LPDDR)

| Work | What it is | Open? | Status |
| :-- | :-- | :-- | :-- |
| **LiteDRAM** (Enjoy Digital) + Antmicro LPDDR4 PHY | DDR3/DDR4/LPDDR4 controller and PHY **for FPGAs** (uses the FPGA's I/Os) | Yes | Used on FPGAs. Not a manufacturable PHY: the "PHY" reuses the FPGA's analogue blocks. **[Verified]** ([AB Open, 2021](https://abopen.com/news/antmicro-adds-an-lpddr4-phy-to-enjoy-digitals-litedram-releases-test-board/)) |
| **Antmicro / Google, Rowhammer Tester** | Open DRAM test platform on FPGA, DDR4 and DDR5 RDIMM | Yes | FPGA only. **[Verified]** ([Google Open Source, February 2023](https://opensource.googleblog.com/2023/02/supporting-ddr4-and-ddr5-rdimms-in-open-source-dram-security-testing-framework.html)) |
| **Antmicro "Tristan" LPDDR4 controller and PHY** | LPDDR4 controller with a DFI interface, PHY for Xilinx 7-series FPGAs | Licence not read | FPGA. **[Verified for the DFI interface]**, licence **[To verify]** ([DeepWiki](https://deepwiki.com/antmicro/lpddr4-dram-controller-integration-soc)) |
| **Berkeley, LPDDR4X controller generator** | Open controller generator (logic) | Yes (controller) | 2023 tech report; the PHY is not covered. **[Verified for the title]**, details **[To verify]** ([EECS-2023-142](https://www2.eecs.berkeley.edu/Pubs/TechRpts/2023/EECS-2023-142.html)) |
| **luyanaa/ddr-phy** | "SDRAM/DDR/DDR2 PHY for open-source PDKs" | Yes | Individual project; status and validation **[To verify]** (page not read: the fetch service's rate limit) |
| **RPTU Kaiserslautern-Landau (Germany)** | x32 LPDDR4X PHY in **GF 12 nm**, with a RISC-V subsystem for training | **Not published** | Silicon measured at 1.6 and 2.133 Gbit/s per pin; 4.266 Gbit/s in simulation only. **[Verified]** ([Mestice et al.](https://kluedo.ub.rptu.de/frontdoor/deliver/index/docId/13119/file/A_4.266_Gbps_pin_LPDDR4X_PHY_with_an_Integrated_RISC-V_Subsystem_Optimized_for_Large_Bump_Pitch.pdf); [Feldmann et al., arXiv 2503.11654](https://arxiv.org/html/2503.11654v1)) |

**Finding:** no open, manufacturable, silicon-proven DRAM PHY. The Kaiserslautern work shows that a **European university team** can design and measure an LPDDR4X PHY at 12 nm. It is the natural partner for a future open PHY, if its authors agree to publish it. **[Inferred]**

### 3.2 GPU VRAM (GDDR6, GDDR7, HBM)

- **No open GDDR6/GDDR7 or HBM PHY was found.** **[Verified by absence]**
- Even the most advanced open chip, Occamy (ETH Zurich, GF 12 nm, 2.5D), uses an **HBM2E controller and PHY licensed from Rambus**. The Arm standard cells, the Synopsys flow and the process are also closed; only the logic RTL is open. **[Verified]** ([arXiv 2511.15564, November 2025](https://arxiv.org/html/2511.15564v1))

Detailed VRAM comparison in section 6.

### 3.3 SerDes (PCIe, fast Ethernet, USB 3)

| Work | Rate | Process | Status |
| :-- | :-- | :-- | :-- |
| **OpenSerDes** (Purdue, 2021) | 2 Gbit/s | SkyWater 130 nm (open PDK) | All-digital, **post-layout simulation only**, 438 mW. GDS published. **[Verified]** ([arXiv 2105.13256](https://arxiv.org/abs/2105.13256v1)) |
| **DragonPHY** (Stanford) | Not given on the page | Not given | Analogue front end "designed, taped out and tested", digital equaliser taped out. Repository [StanfordVLSI/dragonphy2](https://github.com/StanfordVLSI/dragonphy2). **[Verified]** ([Stanford VLSI](https://vlsi.stanford.edu/research/open-source-phy)); rate, node and licence **[To verify]** |
| **TU Eindhoven + IHP**, analogue 8-PAM demapper | 1 Gbit/s | IHP SG13G2 (open PDK) | Receiver building block, simulated with open tools. **[Verified]** ([arXiv 2603.05127](https://arxiv.org/pdf/2603.05127)) |
| **Berkeley SerDes generators** (BAG) | Very fast transmitters | Advanced processes | Automated generation method; openness of the result **[To verify]** ([EECS-2023-213](https://www2.eecs.berkeley.edu/Pubs/TechRpts/2023/EECS-2023-213.html)) |

**Finding:** open SerDes top out at a few Gbit/s and are mostly research demonstrators. Nothing open comes close to proven PCIe Gen3 (8 GT/s), let alone 25 Gbit/s. **[Inferred]**

**A European asset:** the open **IHP SG13G2 process is SiGe BiCMOS**, whose bipolar transistors are very fast (the process is used for radio and fast optics). It could host **open fast analogue front ends** (drivers, receivers), even though digital logic stays slow on it. **[Inferred]** Exact transit frequencies are **[To verify]** in the [PDK](https://www.github.com/IHP-GmbH/IHP-Open-PDK) documentation.

### 3.4 Chip-to-chip and chiplet links

This is the **most open** area:

- **Bunch of Wires (BoW), Open Compute Project.** Specification 2.0, dated 1 March 2023: 2, 4, 8, 16, 24 or 32 Gbit/s per wire; portable "from 65 nm to 5 nm"; standard organic package or interposer. Licence: contributions under a modified OWF CLA, use under a modified OWFa 1.0 agreement (Open Web Foundation model, designed for royalty-free licensing commitments **[To verify against the text]**). No open reference implementation yet. **[Verified]** ([BoW 2.0 specification](https://www.opencompute.org/documents/bow-specification-v2-0d-final-pdf/)). A proof of silicon exists in GF 14 nm. **[Verified]** ([WikiChip Fuse](https://fuse.wikichip.org/?p=3199))
- **ETH Zurich (PULP) links.** Occamy connects its chiplets with an **all-digital** source-synchronous link (64 Gbit/s on the wide segment) **[Verified]**; later chips use LVDS PHYs (over 1 Tbit/s aggregate). **[Verified]** ([Scheffler, CICC 2026](https://www.pulp-platform.org/docs/cicc2026/Paul_Scheffler_OpenChipletsCICC2026.pdf)). Whether the LVDS PHYs are open is **[To verify]**.
- **IHP Open ADK**: open 2.5D assembly kit on IHP's interposer (see the [foundry options study](foundry-options.md)). **[Verified]**

**Consequence for the CPU ↔ GPU / DSP link**: the [architecture study](board-architecture.md) already proposes an in-house link with an interchangeable physical layer (wide parallel bus first, SerDes later). The sources above confirm that the first, parallel and source-synchronous step can be done openly. **[Inferred]**

---

## 4. What the project needs, and what is truly blocking

| Need | Interface | Rate per pin | FPGA phase | Chip v1 | Blocking? |
| :-- | :-- | :-- | :-- | :-- | :-- |
| CPU RAM | DDR4 / LPDDR4 / DDR5 | 3.2 to 6.4 Gbit/s | LiteDRAM | No open PHY | **Yes** |
| GPU VRAM | GDDR6 or LPDDR5/5X | 6.4 to 20 Gbit/s | DDR4 on FPGA | No open PHY | **Yes** |
| DSP memory | SRAM / SDRAM | Low | Yes | On-chip SRAM or slow SDRAM possible | No **[Inferred]** |
| NVMe SSD | PCIe Gen3 x4 | 8 GT/s | LitePCIe | No open SerDes | **Yes** |
| Fast USB | USB 3.x | 5 to 10 Gbit/s | FPGA transceivers | No open SerDes | **Yes** |
| RJ45 Ethernet | RGMII to external PHY (ADR-007) | 125 MHz DDR | Yes | Yes, simple digital I/O | No |
| CPU ↔ GPU / DSP | In-house parallel link | 0.8 to 4 Gbit/s | Yes | Feasible openly (BoW-type) | No **[Inferred]** |
| Server: 25-100G networking | SerDes 25-112G | 25 to 112 Gbit/s | Corundum | None | Yes, but outside the client machine |

**Conclusion [Inferred]:** the first manufactured client chip needs **three PHY families**: a DRAM PHY (ideally the same for RAM and VRAM), an 8 to 10 Gbit/s SerDes (PCIe Gen3 and USB 3) and simple parallel I/O. 25 Gbit/s is not on the client machine's critical path.

---

## 5. Licensed PHY option: cost, conditions, compatibility

### 5.1 Who sells what

- **Synopsys** (DesignWare DDR5/4, LPDDR5X/5/4X, LPDDR6, PCIe, SerDes), **Cadence** (DDR, LPDDR, GDDR6, PCIe, multi-protocol SerDes), **Rambus** (HBM, GDDR6), and PHYs from foundries or their partners. **[Verified]** for the catalogues ([Synopsys DDR5/4 PHY](https://www.synopsys.com/designware-ip/interface-ip/ddr/ddr54-phy.html), [Cadence LPDDR4X/DDR4 TSMC 16/12 nm](https://www.cadence.com/en_US/home/resources/brochures/lpddr-4X-4-3-ddr4-phy-ip-for-tsmc-16nm-12nm-br.html), [Rambus GDDR6, 2018](https://www.rambus.com/blogs/introducing-rambus-gddr6-memory-phy/)).
- **For GF 22FDX (Dresden)**: Synopsys announced DesignWare IP for this process in 2017, and Uniquify joined the FDXcelerator programme to supply DDR IP for it. **[Verified]** for the announcements ([Synopsys, 20 September 2017](https://news.synopsys.com/2017-09-20-Synopsys-and-GLOBALFOUNDRIES-Collaborate-to-Develop-DesignWare-IP-for-22FDX-R-Process?asPDF=1), [Embedded Computing](https://embeddedcomputing.com/technology/storage/uniquify-joins-fdxcelerator-program-to-deliver-ddr-memory-ip-to-globalfoundries-22fdx-r-technology-platform)); current offer **[To verify]**.

### 5.2 How much it costs (Xavier's question)

Vendors do not publish prices. The few public figures:

| Source (date) | Block | Amount | Status |
| :-- | :-- | :-- | :-- |
| ETNews, Korea, December 2021, citing industry sources and IBS | Fast SerDes, node below 10 nm | **5 to 7 M$** (about 8 bn KRW) | **[Verified]** ([ETNews](https://english.etnews.com/20211222200002)) |
| Same source | USB IP | 1 to 1.3 M$; PCIe and SATA "in a similar range" | **[Verified]** |
| libre-soc list, February 2020 | DDR3 PHY (Symbiotic EDA) | "$300k?" (with a question mark); controller "about $500k" without detail | **[Verified]** for the quote, amounts unconfirmed ([libre-riscv-dev](https://lists.libre-soc.org/pipermail/libre-riscv-dev/2020-February/004459.html)) |

Working ranges, to be confirmed by quotes **[To verify]**:

| Block | Mature node (22 to 28 nm) | Advanced node (16 to 7 nm) | Notes |
| :-- | :-- | :-- | :-- |
| DDR4 / LPDDR4 PHY | 0.3 to 1 M$ | 1 to 2 M$ | Controller often sold separately; we would write our own |
| DDR5 / LPDDR5(X) PHY | Rare at mature nodes | 1.5 to 3 M$ | |
| GDDR6 PHY | Barely available | 2 to 5 M$ | Few vendors (Cadence, Rambus) |
| HBM PHY | Not applicable (interposer needed) | 3 to 7 M$ | Plus interposer and 2.5D assembly costs |
| PCIe Gen3/Gen4 SerDes | 0.5 to 1.5 M$ | 1 to 3 M$ | Consistent with ETNews's USB/PCIe range |
| 25 to 112 Gbit/s SerDes | Not available | 3 to 7 M$ | Consistent with ETNews (5 to 7 M$ below 10 nm) |

These ranges match those already given to Xavier in the discussion, except for the **fast SerDes**, where the only public source gives **more** (5 to 7 M$ at advanced nodes, against the 1 to 3 M$ quoted). **[Inferred]**

**On top of the licence fee [To verify]:**

- **Per-chip royalties**: some licences include them (common at Rambus and some SerDes vendors), others do not;
- **Porting** if the PHY does not yet exist on our process (non-recurring engineering fees, often of the same order as the licence);
- **One licence per process**: making the same chip at TSMC in Taiwan and at ESMC in Dresden (same process) could fall under a single licence, but a fallback to GF 22FDX needs another PHY;
- **Integration and qualification support.**

For comparison: designing a complete chip cost about 51 M$ at 28 nm according to IBS (same article). **[Verified]** Licensed PHYs are thus a real but minority share of a first chip's budget. **[Inferred]**

### 5.3 Xavier's "no firmware" condition

This is the most important point of this section:

- **Synopsys trains all its DDR PHYs with firmware running inside the PHY**: "Synopsys uses this method of training in all of our DesignWare DDR PHY IP". **[Verified]** ([Synopsys, 20 July 2020](https://www.synopsys.com/articles/firmware-based-training-ddr-ip.html))
- This firmware is distributed **as binaries**: for example, NXP i.MX 8M chips load `lpddr4_pmu_train_1d_imem.bin` and related files, stored under `firmware/ddr/synopsys` in NXP's `firmware-imx` package. **[Verified]** for the files ([u-boot, October 2021](https://lists.denx.de/pipermail/u-boot/2021-October/464113.html)); their exact licence (NXP agreement) **[To verify]**.
- **Consequence:** a Synopsys DDR PHY, as sold, **contradicts ADR-011** (no closed firmware) and Xavier's condition. **[Inferred]**
- **Other modes exist.** For its GDDR6 PHY, Rambus describes a mode where **the memory controller**, not the PHY, drives training ("PHY independent mode"). **[Verified]** ([Rambus, 2018](https://www.rambus.com/blogs/introducing-rambus-gddr6-memory-phy/)) With this kind of PHY, training can be done by **our open controller** or **our free firmware** on the VexRiscv I/O core already planned. **[Inferred]**

**Proposed criteria for an acceptable licensed PHY [Inferred, to be decided]:**

1. no processor or microcode in the PHY, or microcode **that we write and publish ourselves**;
2. training and calibration driven by our controller or free firmware, through documented registers;
3. register documentation that can be published (so the free firmware is readable);
4. standard interface to the controller (DFI for memory, PIPE for PCIe/USB), so the PHY can be replaced;
5. no licence clause preventing publication of the rest of the chip under CERN-OHL-S (ADR-009).

A licensed PHY remains a **closed layout** inside an open chip: it cannot be audited transistor by transistor. The risk is comparable to the external Ethernet PHYs already tolerated (ADR-007), but **inside** our chip. **[Inferred]**

### 5.4 Buying an SoC or designing a chip: the Radxa Orion O6 example

Xavier is right to doubt that Radxa paid 1 to 2 M$ for PHYs. It did not need to:

- The Radxa Orion O6 (unveiled 18 December 2024, 199 to 449 $) uses the **CIX P1** SoC, made in **TSMC 6 nm**, with 128-bit LPDDR5 at 5,500 MT/s and PCIe Gen4. **[Verified]** ([CNX Software, 18 December 2024](https://cnx-software.com/2024/12/18/radxa-orion-o6-mini-itx-motherboard-is-powered-by-cix-p1-12-core-armv9-soc-with-a-30-tops-ai-accelerator))
- Radxa **buys the chip ready-made** from CIX. **CIX** paid for the PHY licences (LPDDR5, PCIe, USB…) and the Arm cores, and amortises them over every board and every P1 customer (Radxa, Orange Pi and others). **[Inferred]** The exact vendor of the P1's PHYs is not public. **[To verify]**
- The price is hidden in the chip's price, and so is control: CIX published and then had its reference manual taken down, which devoted only a few pages to DDR; readers report binary blobs for boot configuration. **[Verified for the manual's removal]**, **[Unverified for the blobs]** ([CNX Software, 13 December 2025](https://www.cnx-software.com/2025/12/13/cix-releases-p1-cpu-trm-and-de))

**What this means for EuroOpenPower [Inferred]:**

| Model | Who pays for PHYs | What we control | Compatible with the project? |
| :-- | :-- | :-- | :-- |
| Buy a commercial SoC (Radxa, Raspberry Pi) | The SoC maker, amortised over millions of chips | Nothing in the chip; firmware often closed | **No**: neither OpenPOWER nor open (ADR-003, 011) |
| Design our chip and license PHYs | The project, once per process | Everything except the PHY layout | Possible as a last resort (section 5.3) |
| Design our chip with open PHYs | The project and its partners, once, then shared | Everything | **Goal** |

The project is thus in **CIX's** position, not Radxa's: it designs the chip. A PHY is a **fixed** cost, independent of the number of boards; this is why sharing between projects (section 5.6) matters so much.

### 5.5 PHYs from foundries, shuttles and public programmes

| Source | What exists | For the project |
| :-- | :-- | :-- |
| **IHP (130 nm, open PDK)** | Open PDK and libraries; open IP repository ([IHP-Open-IP](https://ihp-open-ip.readthedocs.io/en/latest/)), which lists no DDR PHY or SerDes **[Verified]** | Nothing to buy, but nothing ready: our PHYs would be the first |
| **GF 22FDX** | Partner ecosystem (Synopsys since 2017, Uniquify for DDR, a SerDes hard macro from Global IP Core announced 17 March 2025 with no published price or rate) **[Verified]** ([Design & Reuse](https://us.design-reuse.com/news/57559/serdes-globalfoundries-22fdx.html)). "22 nm" LPDDR4X PHYs exist at OPENEDGES, foundry not stated **[Verified]** ([Design & Reuse](https://design-reuse.com/sip/lpddr4x-4-phy-ip-for-22nm-ip-51880)) | PHYs there are **paid licences**; GF does not seem to provide a free DDR PHY **[To verify]** with GF |
| **Europractice** | Access to shuttles and tools for universities and SMEs; IP offer per foundry **[To verify]** | Needed for shuttles; PHY offer to ask about |
| **ESA (European Space Agency)** | A DDR2/DDR3 PHY designed for ESA in **ST 65 nm**, RTL available for ESA activities, hard macro licensed through ISD SA; not yet validated on a shuttle at the time of the (undated) document **[Verified]** ([ESA](https://indico.esa.int/event/345/contributions/5451/attachments/3836/5420/QA_-_Hardened_DDR2_3_PHY_development.pdf)) | European precedent: a public body had its own DDR PHY designed so as not to depend on vendors |
| **Chips JU design platform (EuroCDP)** | Launched by the Commission, announced 5 November 2026: 525 M€, coordinated by imec, access to IP, tools, shuttles; grants up to 100 k€ (proof of concept) and up to 16 M€ (development) for **European start-ups and SMEs** **[Verified]** ([eeNews Europe](https://www.eenewseurope.com/en/eu-launches-e525-million-chip-design-platform-to-boost-startups/)) | **Major lead.** A French loi 1901 association is neither a start-up nor an SME: eligibility **[To verify]**; a partner entity could carry the application |

### 5.6 Sharing the cost between European open projects

An open PHY is paid for once, then serves everyone. Leads **[Inferred]**:

- **Joint "open PHYs for 22FDX and IHP" project** with other projects that have the same need: ETH Zurich (PULP) for its chiplets, RPTU Kaiserslautern for LPDDR4X, the OpenHW Foundation (European RISC-V) **[To verify]** for their interest. Each brings engineers or funds; the result is published under CERN-OHL-S.
- **Pooled shuttles**: share slots on IHP and Europractice shuttles to test building blocks (PLL, DDR I/O, BoW link).
- **Public funding**: EuroCDP and Chips JU calls, possibly through a university partner or a lead SME.
- **Collective licence**: if a licensed PHY is still needed at 22FDX, negotiate one licence shared by several open projects; unusual and **[To verify]** with vendors.

---

## 6. GPU VRAM: are we stuck?

Short answer **[Inferred]**: **no for the first generation; yes for reaching RTX 30/40 level as long as no fast PHY is open.** Bandwidth needs grow with GPU power, and the first generations made at 22 nm need little.

### 6.1 Bandwidth needed per generation

Taken from the [architecture study](board-architecture.md) (0.015 to 0.06 byte of VRAM per floating-point operation, an estimate) and extended **[Inferred]**:

| GPU generation | FP32 power | VRAM needed | Possible memory solution |
| :-- | :-- | :-- | :-- |
| FPGA board | 0.05 to 0.2 TFLOPS | 5 to 15 GB/s | FPGA DDR4 (LiteDRAM) |
| **G1: first chip, 22 nm** | 0.5 to 2 TFLOPS **[Inferred]** | 15 to 120 GB/s | **LPDDR4X on 128 to 256 bits: 68 to 136 GB/s** |
| G2: improved 22 nm or 12 nm | 2 to 5 TFLOPS | 60 to 200 GB/s | LPDDR5X on 128 to 256 bits: 170 to 340 GB/s |
| G3: Xavier's target, RTX 30/40 level | 13 to 30 TFLOPS | 360 to 500 GB/s | LPDDR5X on 512 bits (680 GB/s), or GDDR6 on 256 bits (512 GB/s) |
| Beyond | 40 TFLOPS and more | 600 GB/s to 1 TB/s | GDDR7 or HBM |

Bandwidth = bus width × rate per pin ÷ 8. Rates per pin: LPDDR4X 4.266 Gbit/s, LPDDR5 6.4, LPDDR5X 10.67, LPDDR6 up to 14.4 ([Synopsys, 10 February 2026](https://www.synopsys.com/blogs/chip-design/lpddr6-vs-lpddr5x-lpddr5-differences.html)); GDDR6 16 ([Rambus, 2018](https://www.rambus.com/blogs/introducing-rambus-gddr6-memory-phy/)). **[Verified for the rates]**

### 6.2 "LPDDR on a very wide bus", Apple-style

Apple uses no GDDR in its M chips: the unified LPDDR memory sits on a very wide bus, next to the die.

- **M2 Max: 400 GB/s; M2 Ultra (two M2 Max joined): 800 GB/s.** **[Verified]** ([Apple, June 2023](https://www.apple.com/newsroom/2023/06/apple-introduces-m2-ultra/))
- **M4 Max: up to 546 GB/s.** **[Verified]** ([MacRumors, 30 October 2024](https://www.macrumors.com/2024/10/30/apple-announces-m4-max-chip/)). These figures match a 512-bit bus in LPDDR5 then LPDDR5X **[Inferred]**.

**Why this is attractive for us [Inferred]:**

1. **A single PHY type** for the CPU's RAM and the GPU's VRAM: one open LPDDR PHY serves twice.
2. **Lower rate per pin** than GDDR6 (4 to 10 Gbit/s instead of 16 to 20), so a PHY more within reach of a first open effort.
3. **Scale width rather than speed**: add identical channels, which is simpler than designing a faster PHY.
4. **Capacity**: LPDDR allows a lot of memory (128 to 192 GB at Apple), also useful for compute.

**Limits [Inferred]:**

- Many pins: a 512-bit bus needs a large package and tight routing. Apple puts the memory inside the package; an open board would have to solder the LPDDR chips very close to the GPU.
- PHY area grows with bus width, and so does die size.
- With a separate GPU (ADR-006), the GPU alone carries this wide bus.

### 6.3 The GPU's cache reduces the need

NVIDIA increased the L2 cache of its RTX 40 cards sixteenfold (32 MB on the RTX 4060 Ti, 128-bit bus) and measures **just over 50% less VRAM traffic** on average; an Ada card at 288 GB/s performs like an Ampere card at 554 GB/s in an isolated test. **[Verified]** ([NVIDIA, May 2023](https://www.nvidia.com/en-us/geforce/news/rtx-40-series-vram-video-memory-explained/)) A large cache in the Vortex chip is digital logic and SRAM, hence **fully open**. It is a lever worth studying to offset slower VRAM. **[Inferred]** SRAM area at 22 nm limits this lever. **[To verify]**

### 6.4 When GDDR6/7 or HBM become unavoidable

**[Inferred]**:

- **GDDR6** becomes useful around 10 to 20 TFLOPS if we want to keep a 256-bit bus on a conventional board. A 512-bit LPDDR5X bus can replace it, at the cost of more pins.
- **GDDR7 or HBM** become necessary beyond 600 GB/s to 1 TB/s, i.e. beyond the RTX 30/40 target. HBM has a low rate per pin (electrically simpler) but needs a 2.5D interposer and is hard to source for a small buyer **[To verify]**. IHP's open interposer would be the European route.
- **Practical conclusion:** Xavier's RTX 30/40 target can be reached **without GDDR**, with an open LPDDR5X PHY on a wide bus and a large cache. The real prerequisite is therefore an **open LPDDR PHY that scales to about 10 Gbit/s**, on a node finer than 22 nm.

### 6.5 VRAM recommendation

1. **G1 (22 nm)**: open LPDDR4X PHY, **shared** by CPU and GPU designs, 128 to 256 bits on the GPU side.
2. **G2**: LPDDR5X, same PHY family, higher rate.
3. **G3 (RTX 30/40 target)**: LPDDR5X on 512 bits plus a large L2 cache, at 12 nm or finer; licensed GDDR6 only if the open PHY is not ready.
4. **Beyond**: GDDR7 or HBM, depending on open PHYs and European 2.5D assembly.

This changes the assumption in the [architecture study](board-architecture.md), which planned GDDR6 for the final chip: GDDR6 remains possible but is no longer the main path.

---

## 7. Making the PHY replaceable from one generation to the next

Xavier is right: for a given chip, the PHY is frozen in silicon. The goal is that **changing it in the next generation does not touch anything else**. Three measures, to be set early in the architecture **[Inferred]**:

1. **Standard interfaces between the open controller and the PHY.**
   - Memory: **DFI** (DDR PHY Interface), spoken by almost all DRAM PHYs (Synopsys, Cadence) and already used by Antmicro's controller **[Verified]**. The specification is "available upon execution of license" **[Verified]** ([ConsortiumInfo](https://consortiuminfo.org/list/dfi-ddr-phy-interface/)); its terms and compatibility with publishing under CERN-OHL-S are **[To verify]**.
   - PCIe / USB 3: the **PIPE** interface between controller and SerDes. **[To verify]**: access terms for the specification.
   - Chiplet links: **BoW**.
2. **PHYs grouped in a separate I/O chiplet.** CPU cores and the GPU stay on their own dies; only the small I/O chiplet changes when moving from a licensed PHY to an open one, or from one process to another. This fits the chiplet approach of the [server study](server-variant.md) and IHP's open kit. Cost: one more chip-to-chip link, so a little latency and power.
3. **Unchanged software.** The open memory controller keeps the same registers from one generation to the next; only the "training" part of the free firmware depends on the PHY. The Linux kernel and drivers see no difference.

---

## 8. Proposed roadmap towards open PHYs

| Step | Content | Process | For | Possible partners |
| :-- | :-- | :-- | :-- | :-- |
| P0 (now) | FPGA: LiteDRAM, LitePCIe, FPGA transceivers | FPGA | FPGA board | Enjoy Digital, Antmicro |
| P1 | Open building blocks: simple DDR I/O, PLL/DLL, impedance calibration, BoW-type parallel link | IHP SG13G2 / SG13CMOS (free shuttles < 2 mm²) | 100% open demonstrator | IHP, TU Eindhoven |
| P2 | Slow DDR3/DDR4 or reduced-rate LPDDR4 PHY, fully open | IHP 130 nm | 1 to 2-core demonstrator | IHP, ETH Zurich |
| P3 | Full-speed open LPDDR4X PHY; layout publishable within the PDK's rules | GF 22FDX or GF 12 nm | First client chip | RPTU Kaiserslautern, ETH Zurich (PULP), Fraunhofer |
| P4 | Open 8 to 16 Gbit/s SerDes (PCIe Gen3/Gen4, USB 3) | 22 nm or finer | Replace the licensed SerDes | Stanford (DragonPHY) for the method; European labs |
| P5 | LPDDR5X, then GDDR / HBM; 25G+ SerDes for the server | 16 to 7 nm | Later generations, server | Consortium, public funding (Chips JU) **[To verify]** |

**Feasibility of an open PHY at 22 nm [Inferred]:** this is the most favourable node on the roadmap. The target rates are modest (LPDDR4X at 3.2 to 4.266 Gbit/s, PCIe Gen3 at 8 GT/s), well below what the process allows. A European team has already measured an LPDDR4X PHY at 2.133 Gbit/s in 12 nm (section 3.1), which shows the level of difficulty. In practice, the first 22 nm chip could combine: an open LPDDR4X PHY, possibly at reduced rate on the first tape-out; an open BoW-type link to the GPU and DSP; and, for the SSD's PCIe, either an open 5 to 8 Gbit/s SerDes or a licensed SerDes meeting section 5.3. The schedule mostly depends on recruiting analogue engineers.

**Hard points [Inferred]:**

- **Publishing a PHY drawn on a closed PDK.** For GF 22FDX or TSMC, the PHY layout is covered by the PDK's NDA: we can publish the schematic, the method and the generators, but not the GDS file. Only PHYs on IHP (and other open PDKs) will be open end to end. **[To verify]** with each foundry.
- **Skills.** This is analogue electronics work, distinct from RTL. A small group of analogue engineers must be recruited; the [call for contributors](../outreach/call-for-contributors.md) should mention it.
- **Funding.** Several fabrication rounds per PHY. European programmes (Chips JU, design platforms) are a lead **[To verify]**.

---

## 9. ADR proposal (not decided)

If Xavier wishes, an **ADR-019 "PHY rule"** could set the following. **This is a proposal, not a decision.**

- **Principle:** every PHY integrated in our chips is **open by default**.
- **Possible exception, as a last resort, if no open PHY fits:** a licensed PHY is tolerated only if it meets the five criteria of section 5.3 (no closed firmware, training by our free code, documented registers, standard interface, licence compatible with CERN-OHL-S).
- **Isolation:** licensed PHYs sit in the I/O chiplet, behind standard interfaces (DFI, PIPE, BoW), to be replaced by open PHYs as soon as they exist.
- **Transparency:** each licensed PHY is listed publicly, with its vendor, version, terms and planned replacement date.
- **Ongoing work:** the project maintains a working group on open PHYs (roadmap in section 8).

Options for Xavier to decide:

- **A.** Adopt this rule (open by default, framed exception).
- **B.** Forbid any licensed PHY, even if it delays the manufactured chip or limits its rates.
- **C.** Defer the decision until after the FPGA board, which does not need it.

---

## 10. Uncertain points to verify

- Real PHY prices (Synopsys, Cadence, Rambus, foundry quotes), royalties, porting costs.
- List of commercial DDR PHYs **without** embedded firmware, and their register documentation.
- DFI and PIPE licence terms, and compatibility with CERN-OHL-S.
- Actual status of `luyanaa/ddr-phy`, of the `dragonphy2` repository (rate, node, licence) and of ETH Zurich's LVDS PHYs.
- Willingness of the Kaiserslautern team to publish its LPDDR4X PHY; publication rules of the GF 12 nm PDK.
- Availability of LPDDR4X/LPDDR5X and HBM chips for a small buyer.
- Performance of IHP SG13G2's SiGe transistors for SerDes front ends.
- Vendor of the CIX P1 SoC's PHYs; GF's PHY offer for 22FDX (free or not) and Europractice's.
- Eligibility of an association, or of a partner entity, for the EuroCDP platform; interest of ETH Zurich, RPTU and the OpenHW Foundation in a joint open-PHY project.
- Realistic GPU L2 cache size at 22 nm; actual power of a Vortex GPU made at 22 nm.

## Main sources (consulted 5 December 2026)

- P. Scheffler, *Open Chiplets*, CICC 2026: <https://www.pulp-platform.org/docs/cicc2026/Paul_Scheffler_OpenChipletsCICC2026.pdf>
- *Toward Open-Source Chiplets for HPC and AI: Occamy and Beyond*, arXiv 2511.15564 (November 2025): <https://arxiv.org/html/2511.15564v1>
- M. Mestice et al., *A 4.266 Gbps/pin LPDDR4X PHY with an Integrated RISC-V Subsystem*, RPTU: <https://kluedo.ub.rptu.de/frontdoor/deliver/index/docId/13119/file/A_4.266_Gbps_pin_LPDDR4X_PHY_with_an_Integrated_RISC-V_Subsystem_Optimized_for_Large_Bump_Pitch.pdf>
- J. Feldmann et al., *Enhanced LPDDR4X PHY in 12 nm FinFET*, arXiv 2503.11654: <https://arxiv.org/html/2503.11654v1>
- OpenSerDes, arXiv 2105.13256 (2021): <https://arxiv.org/abs/2105.13256v1>
- Stanford VLSI, Open Source PHY: <https://vlsi.stanford.edu/research/open-source-phy>
- BoW 2.0 specification (OCP, March 2023): <https://www.opencompute.org/documents/bow-specification-v2-0d-final-pdf/>
- Synopsys, *Advantages of Firmware-Based Training in High-Speed DDR IP* (July 2020): <https://www.synopsys.com/articles/firmware-based-training-ddr-ip.html>
- ETNews, semiconductor IP prices (December 2021): <https://english.etnews.com/20211222200002>
- Rambus, GDDR6 PHY (January 2018): <https://www.rambus.com/blogs/introducing-rambus-gddr6-memory-phy/>
- Synopsys, LPDDR6 vs LPDDR5X (February 2026): <https://www.synopsys.com/blogs/chip-design/lpddr6-vs-lpddr5x-lpddr5-differences.html>
- CNX Software, Radxa Orion O6 and CIX P1 SoC (December 2024): <https://cnx-software.com/2024/12/18/radxa-orion-o6-mini-itx-motherboard-is-powered-by-cix-p1-12-core-armv9-soc-with-a-30-tops-ai-accelerator>
- ESA, DDR2/DDR3 PHY in ST 65 nm (Q&A, undated): <https://indico.esa.int/event/345/contributions/5451/attachments/3836/5420/QA_-_Hardened_DDR2_3_PHY_development.pdf>
- eeNews Europe, EuroCDP design platform (November 2026): <https://www.eenewseurope.com/en/eu-launches-e525-million-chip-design-platform-to-boost-startups/>
- Apple, M2 Ultra (June 2023): <https://www.apple.com/newsroom/2023/06/apple-introduces-m2-ultra/>; MacRumors, M4 Max (October 2024): <https://www.macrumors.com/2024/10/30/apple-announces-m4-max-chip/>
- NVIDIA, RTX 40 VRAM and the role of L2 cache (May 2023): <https://www.nvidia.com/en-us/geforce/news/rtx-40-series-vram-video-memory-explained/>
