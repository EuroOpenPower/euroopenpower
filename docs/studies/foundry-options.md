# Study: foundry options (Europe and Taiwan) for the OpenPOWER CPU

> **Study document, not a decision.** This text gathers sourced facts, estimates and lines of work. Project decisions live in [`docs/decisions/`](../decisions/README.md); where they differ, the ADRs prevail.
>
> *French version: [filieres-gravure.md](filieres-gravure.md).*
>
> **Study date: 5 December 2026.** Industry prices and schedules change quickly: every figure is dated and must be re-checked before any purchasing decision.

Legend used throughout:

- **[Verified]**: fact read in the cited source, at the stated date.
- **[Inferred]**: the author's estimate or reasoning from sources, not measured on our own design.
- **[To verify]**: plausible but not confirmed by a source read for this study.

Requested by Xavier Bertaux on 5 December 2026 after asking "which node should the chip be made on?", then extended to Taiwan: *"the fab does not affect the firmware; we only take the risk that geopolitics gets involved and blocks it, but in that case we would still have a fallback on a European fab."*

---

## 1. Summary

- **The three-step path holds, but the frequencies quoted in the discussion were too optimistic.**
  - **130 nm at IHP (Germany)**: tens of MHz, not hundreds. A Linux-capable 64-bit RISC-V chip built entirely with open tools on this process reaches 77 to 97 MHz. **[Verified]**
  - **22 nm FD-SOI at GlobalFoundries Dresden**: about 1 GHz for a simple in-order core. A core comparable to Microwatt signs off at 0.9 GHz worst case and reaches 1.7 GHz in silicon at high voltage. **[Verified]** For Microwatt: 0.6 to 1.2 GHz. **[Inferred]**
  - **3 GHz** requires an out-of-order core with a long pipeline **and** an experienced physical-design team. It is conceivable at 16/12 nm and more comfortable at 7 nm and below. **[Inferred]**
- **ESMC (TSMC in Dresden) is confirmed for 28/22 nm and 16/12 nm, with production targeted for 2027.** **[Verified]** It runs TSMC processes, so a single design could target both Taiwan and Dresden. This is the best "dual path" option at moderate cost. **[To verify]** with TSMC.
- **"Nothing below 7 nm in Europe" needs correcting.** Intel makes its Intel 3 process in Ireland, the most advanced node manufactured in Europe, but for its own processors; access for outside customers is not documented. **[Verified for the process, To verify for access]** GlobalFoundries is preparing "FDX Fusion" in Dresden, a 7 nm-class FD-SOI, with an initial PDK in mid-2027 and production in 2028. **[Verified]**
- **Only IHP offers a fully open European path today** (open PDK, open tools, shuttles dedicated to open-source projects). Every other node, European or Taiwanese, has an NDA PDK; the RTL stays open, the physical layout does not. **[Verified]**
- **Taiwan brings performance, Europe brings supply security.** As Xavier says, the fab changes neither the RTL, the ISA nor the firmware. The cost of a dual path depends on the choice: low if both fabs use the same TSMC process (Taiwan and ESMC), high if the fallback is another foundry (GF 22FDX), since physical design, masks and qualification must be redone (section 7).

---

## 2. What must be fabricated

Assumptions taken from the [CPU study](cpu-feasibility-study.md) and the server study (PR #20, in progress) **[Inferred]**:

- **Consumer chip**: 8 cores, private L1, 256 KB L2 per core, 8 MB shared L3, DDR memory controller, fast I/O.
- **Chiplet**: the same 8-core die would serve the client machine (1 chiplet) and the server (4 to 8 chiplets).
- **Core**: Microwatt for the first chip (ADR-012), then an out-of-order core developed in parallel to target 3 GHz.

---

## 3. European options

### 3.1 IHP, Frankfurt (Oder), Germany: 130 nm, open PDK

| Item | Finding |
| :-- | :-- |
| Processes | SG13G2 (130 nm BiCMOS) and SG13CMOS (130 nm CMOS), 200 mm wafers. **[Verified]** for processes ([Europractice 2026](https://europractice-ic.com/schedules-prices-2026/)), **[To verify]** for wafer diameter |
| Openness | [Open PDK on GitHub](https://www.github.com/IHP-GmbH/IHP-Open-PDK), works with LibreLane / OpenROAD. **[Verified]** |
| 2026 open-source shuttles | SG13G2 open source: €2,800/mm² (one run, 7 September 2026). SG13CMOS / SG13CMOS5L open source: €1,000 to €1,500/mm² (three runs: March, June, October). Cumulative-area conditions (over 100 or 150 mm² on the run) to clarify with Europractice. **[Verified]** ([Europractice, read 5 December 2026](https://europractice-ic.com/schedules-prices-2026/)) |
| Standard shuttles | SG13G2: €5,110 to €7,300/mm² depending on status, 0.8 mm² minimum, 40 dies delivered. **[Verified]** |
| Free programme | IHP offers free shuttle slots for non-commercial, open-licensed designs under 2 mm². **[Verified]** ([Hackster](https://www.hackster.io/news/ihp-offers-open-source-chip-designs-a-shot-at-a-free-130nm-bicmos-production-run-b88d98620be9), undated article, about 2025) |
| Chiplets | IHP publishes an open 2.5D assembly kit (Open ADK, royalty-free ".chiplet" format) on its IntM4TM2 interposer, presented in July 2026. **[Verified]** ([Leibniz](https://www.leibniz-gemeinschaft.de/en/about-us/whats-new/news/forschungsnachrichten-single/newsdetails/offenes-chiplet-design)). IntM4TM2 interposer: €720 to €900/mm² on shuttle. **[Verified]** |
| Measured frequency | Basilisk (ETH Zurich, 2024): Linux-capable 64-bit RISC-V SoC, 1.1 million gates, 34 mm², **77 MHz** (97 MHz with more aggressive tuning), synthesis and place-and-route with Yosys and OpenROAD. The authors estimate they are within 50% of commercial tools. **[Verified]** ([arXiv 2406.15107](https://arxiv.org/html/2406.15107v1)) |

**For the project [Inferred]**: Microwatt with FPU, MMU and L1 caches would fit in about 10 to 20 mm² and run at about 40 to 100 MHz. An 8-core chip with L3 makes no sense at this node (several hundred mm²). IHP is useful to:

1. master the open flow end to end on a real Microwatt core;
2. test isolated blocks (FPU, cache, chiplet link) in the free programme under 2 mm²;
3. demonstrate a fully open, European 1–2 core chip, a strong argument for the mission.

Cost of a 15 mm² Microwatt test chip **[Inferred]**: about €15,000 to €23,000 on SG13CMOS open source, about €42,000 on SG13G2 open source, if the cumulative-area conditions are met.

### 3.2 GlobalFoundries, Dresden, Germany: 22 nm FD-SOI (22FDX)

| Item | Finding |
| :-- | :-- |
| Process | 22 nm FD-SOI (22FDX), made in Dresden. **[Verified]** ([CPU study](cpu-feasibility-study.md), [heise](https://heise.de/-10434816)) |
| Openness | NDA PDK; cell and memory libraries from GF or third parties. The RTL stays open. **[Verified]** OpenROAD can in principle run on an NDA PDK, but most published 22FDX chips use commercial tools. **[To verify]** |
| 2026 shuttles | €16,200 to €17,820/mm², 4 mm² minimum, 8 runs a year; mini@sic (universities) €21,800 to €23,980/mm² from 1 mm². **[Verified]** ([Europractice](https://europractice-ic.com/schedules-prices-2026/)) |
| Production | 22/12FDX wafer: about $3,200 (range $2,500 to $3,900), 2026 estimate. 22 nm mask set: not published; about $1M to $1.5M by analogy with 28 nm ($1M) and 12 nm ($1.4M). **[Verified]** for wafers and neighbouring nodes ([Silicon Analysts](https://siliconanalysts.com/data/wafer-pricing)), **[Inferred]** for 22 nm masks |
| Capacity and outlook | €1.1bn SPRINT project: over one million wafers a year by end 2028. "FDX Fusion", 7 nm-class FD-SOI: demonstrator early 2027, initial PDK mid-2027, production 2028, subject to IPCEI funding. **[Verified]** ([Unite.AI, 9 October 2026](https://unite.ai/globalfoundries-tops-out-dresden-fab-expansion-and-unveils-fdx-fusion)) |
| Measured frequency | Ariane (64-bit RISC-V, 6 stages, in order, Linux-capable, similar complexity to Microwatt): signed off at 902 MHz worst case (0.72 V, 125 °C); 220 MHz to 1.7 GHz measured in silicon between 0.5 and 1.15 V. Core without caches: 210,000 gates. **[Verified]** ([Zaruba and Benini, 2019](https://arxiv.org/pdf/1904.05442)) |

**For the project [Inferred]**: Microwatt would reach 0.6 to 1.2 GHz (its pipeline was not tuned for frequency); a well-designed out-of-order core, 1.2 to 2 GHz. An 8-core chip with L2 and L3 would be about 40 to 60 mm². An 8 to 10 mm² test shuttle (2 cores) would cost about €130,000 to €180,000. This is the **first credible real European chip**, and the natural "fallback" node. FD-SOI also allows body-bias tuning to trade speed for power.

Note: GlobalFoundries' **12 nm (12LP+)** is also offered on shuttle (€25,000 to €27,500/mm², 4 mm² minimum) **[Verified]**, but it is made in the United States (Malta), not Dresden. **[To verify]**

### 3.3 ESMC, Dresden, Germany: TSMC 28/22 nm and 16/12 nm

| Item | Finding |
| :-- | :-- |
| Shareholders | TSMC (majority), Bosch, Infineon, NXP. **[Verified]** ([Tom's Hardware](https://www.tomshardware.com/tech-industry/tsmcs-joint-european-venture-esmc-breaks-ground-on-german-fab)) |
| Processes | 28/22 nm planar and 16/12 nm FinFET, the EU's first pure-play FinFET foundry. 40,000 300 mm wafers a month at full capacity. **[Verified]** ([TrendForce, 20 November 2025](https://www.trendforce.com/news/2025/11/20/news-tsmc-dresden-fab-reportedly-wraps-structural-build-eyes-equipment-move-in-in-2h26/)) |
| Schedule | Groundbreaking August 2024; equipment move-in in the second half of 2026; production targeted for end 2027. **[Verified]** |
| Openness | TSMC NDA PDK. **[Verified]** |
| Access for a small project | Not documented. Output will first serve the shareholders' automotive and industrial needs. TSMC shuttles go through Europractice, but nothing says they will be fabricated in Dresden. **[To verify]** |

**For the project [Inferred]**: at 16/12 nm, Microwatt would reach 1 to 1.5 GHz, an out-of-order core 2 to 3 GHz. **3 GHz is physically possible at this node** (commercial processors exceeded 4 GHz at 12 nm, such as AMD's Ryzen 2000 made at GlobalFoundries **[To verify]**), but with professional physical-design teams. For a volunteer project, 2 to 2.5 GHz is more realistic. The 8-core chip would be about 30 to 45 mm².

### 3.4 Other European sites

| Site | Status | Relevance |
| :-- | :-- | :-- |
| **Intel, Leixlip (Ireland)** | Intel 3, EUV process, "the most advanced technology manufactured in Europe" according to Intel; new €5bn investment announced July 2026 for Xeon. **[Verified]** ([TrendForce, 14 July 2026](https://www.trendforce.com/news/2026/07/14/news-intel-pours-e5b-into-ireland-fab-doubling-down-on-intel-3-as-europes-most-advanced-chip-node/)) | Only leading-edge node in Europe. Access for outside customers not documented. **[To verify]** |
| **Intel, Magdeburg (Germany)** | Project cancelled. **[Verified]** ([Tom's Hardware](https://www.tomshardware.com/tech-industry/intel-commits-5-7-billion-to-ireland-one-year-after-cancelling-its-german-and-polish-fab-projects)) | None |
| **STMicroelectronics, Crolles (France)** | 28 nm FD-SOI offered on Europractice shuttles (€9,000/mm²), but no run in 2026. The joint 300 mm fab with GlobalFoundries has been suspended since January 2025. **[Verified]** ([Europractice](https://europractice-ic.com/schedules-prices-2026/), [eeNews, 21 January 2025](https://www.eenewseurope.com/fr/la-fab-st-glofo-prevue-a-crolles-ne-se-fera-pas/)) | Low for now. CMP (Grenoble) also offers this process. **[To verify]** |
| **FAMES pilot line, CEA-Leti (Grenoble)** | Chips Act FD-SOI pilot line (€830M), inaugurated 30 January 2026, open to SMEs, start-ups and labs through open calls (2nd call planned for 2026). **[Verified]** ([European Commission](https://digital-strategy.ec.europa.eu/en/news/fames-pilot-line-inaugurated-advance-ultra-low-power-semiconductors-europe)) | Research, not production. Partnership option for future FD-SOI nodes (10 nm and below **[To verify]**) |
| **APECS pilot line (Fraunhofer and 9 partners)** | Chips Act pilot line for advanced packaging and chiplets, €730M over 4.5 years, access announced for SMEs and start-ups. Started December 2024. **[Verified]** ([Fraunhofer IIS](https://www.iis.fraunhofer.de/en/pr/2024/press_release_start_apecs_pilot_line.html)) | European chiplet assembly |

---

## 4. The Taiwanese option (TSMC)

As Xavier Bertaux points out, fabricating in Taiwan changes neither the RTL, the ISA nor the firmware, which stay open and auditable. The risk is **supply** (blockade, tensions, priority given to large customers), not openness.

| Node | Shuttles (Europractice 2026) | Wafer (estimate) | Mask set (estimate) | Microwatt frequency **[Inferred]** | Out-of-order core frequency **[Inferred]** | 8 cores + caches area **[Inferred]** |
| :-- | :-- | :-- | :-- | :-- | :-- | :-- |
| 28 nm HPC+ | 8 runs; mini@sic about €8,500 to €10,600 for 1 mm² | ~$3,000 | ~$1M | 0.6 to 1.1 GHz | 1.2 to 1.8 GHz | 45 to 60 mm² |
| 16/12 nm FinFET | 6 runs; mini@sic €26,600 to €30,600 for 1 mm², then €2,570 to €2,830 per 0.1 mm² | ~$5,500 | ~$1.8M | 1 to 1.5 GHz | 2 to 3 GHz | 30 to 45 mm² |
| 7 nm (N7) | 2 runs, price on request | ~$9,500 | ~$3.5M | 1.3 to 2 GHz | 2.5 to 3.5 GHz (IBM estimates 2.4 to 3.9 GHz for A2O) | 18 to 28 mm² |
| 5 nm (N5/N4) | No Europractice shuttle listed | ~$18,500 (low confidence) | ~$6.5M | Not worthwhile for Microwatt | 3 to 4 GHz | 14 to 22 mm² |
| 3 nm (N3) | No Europractice shuttle listed | $20,000 to $27,000 | ~$15M | Not worthwhile for Microwatt | 3 to 4+ GHz, at lower power | 11 to 18 mm² |

Sources **[Verified]**: shuttles ([Europractice, 2026](https://europractice-ic.com/schedules-prices-2026/)); wafers and masks ([Silicon Analysts, page updated 2026, sources from 2024 to 2026, high-volume prices, add 20 to 40% for small volumes](https://siliconanalysts.com/data/wafer-pricing)); 3 nm and 2 nm ([TrendForce, 8 October 2025](https://www.trendforce.com/news/2025/10/08/news-tsmc-2nm-reportedly-up-10-20-far-below-rumored-50-3-7nm-to-rise-single-digit-in-2026/): $25,000 to $27,000 at 3 nm, ~$30,000 at 2 nm); TSMC increases of up to 10% planned for 2027 ([TrendForce, 22 July 2026](https://www.trendforce.com/news/2026/07/22/news-tsmc-reportedly-plans-up-to-10-price-hikes-in-2027-with-extra-hpc-premiums-apple-nvidia-in-focus/)).

Notes **[Inferred]**:

- Area does not shrink as fast as the node name: caches and especially interfaces (DDR, I/O) shrink little.
- The total cost of a chip is not just masks: commercial design tools, physical blocks (DDR PHY, PCIe), verification. According to [Silicon Analysts (March 2026)](https://siliconanalysts.com/analysis/fabless-startup-tapeout-cost-guide), a complete project costs $5M to $30M between 28 and 7 nm, and $30M to over $100M at 5 and 3 nm. **[Verified]** (publisher's estimate)
- **Below 7 nm, a chip costs more to design than to make.** For a pre-order-funded project, 16/12 nm and 7 nm are the most reasonable Taiwanese nodes.
- TSMC does not deal directly with small customers: access is through Europractice or an approved design centre (see the CPU study).

---

## 5. Cost of an 8-core chip by volume

Calculation **[Inferred]**: 300 mm wafers, defect density 0.1 per cm², mid-range areas from above, wafer and mask prices from section 4. **Fabrication only**: no design, packaging or test (add about $10 to $30 per chip), no margin.

| Option | Area | Good dies per wafer (approx.) | Cost per chip: 1,000 units | 10,000 units | 100,000 units |
| :-- | :-- | :-- | :-- | :-- | :-- |
| GF 22FDX, Dresden | 50 mm² | ~1,250 | ~$1,500 | ~$150 | ~$18 |
| TSMC 28 nm, Taiwan | 55 mm² | ~1,150 | ~$1,000 | ~$100 | ~$13 |
| TSMC 16/12 nm, Taiwan or ESMC | 35 mm² | ~1,850 | ~$1,800 | ~$185 | ~$21 |
| TSMC 7 nm, Taiwan | 22 mm² | ~3,000 | ~$3,500 | ~$350 | ~$38 |
| TSMC 5 nm, Taiwan | 16 mm² | ~4,150 | ~$6,500 | ~$650 | ~$70 |
| TSMC 3 nm, Taiwan | 13 mm² | ~5,150 | ~$15,000 | ~$1,500 | ~$155 |

Reading: up to about 10,000 units, **masks set the price**. A pre-order campaign of a few thousand boards can fund a 22 or 28 nm chip, hardly a 7 nm chip, and not a 3 nm chip. Before production masks, **shuttles** validate silicon for tens to hundreds of thousands of euros.

---

## 6. Chiplet compatibility

| Standard | Finding | Relevance |
| :-- | :-- | :-- |
| **Bunch of Wires (BoW)**, Open Compute Project | Physical-layer specification released under an open licence in July 2022, designed for non-advanced nodes and simple organic packages; used by at least 10 companies. **[Verified]** ([eeNews](https://www.eenewseurope.com/en/open-source-chiplet-interconnect-spec-aims-for-composable-silicon)). Version 2.0d published by OCP. **[Verified]** ([OCP](https://www.opencompute.org/documents/bow-specification-v2-0d-final-pdf/)) | Most compatible with the project's openness and with IHP or 22FDX |
| **UCIe** | Dominant industry standard (version 2.0 in August 2024). The consortium offers no central licensing mechanism; standard-essential patents may require licences on "reasonable and non-discriminatory" terms. **[Verified]** ([Legal500, 1 August 2025](https://www.legal500.com/intelligence/united-states/intellectual-property/the-chiplet-shift-evolving-interface-standards-and-commercial-ecosystems)). Compatibility with CERN-OHL-S (ADR-009): **[To verify]** | Industry interoperability, but licensing risk |
| **IHP Open ADK** | Open 2.5D assembly kit, royalty-free ".chiplet" format with no patent claims, on IHP interposer. **[Verified]** | Fully open, European chiplet demonstrators |

**Link with the dual path [Inferred]**: chiplets spread the risk. The I/O chiplet (memory controller, Ethernet, PCIe for M.2 SSDs) does not need a fine node and can stay in Europe (22FDX). Only the core chiplet benefits from 7 nm in Taiwan. If supply is blocked, only the core chiplet is replaced by a slower European version with the same BoW interface, package and board. Assembly can be done in Europe (APECS pilot line, IHP).

---

## 7. The Europe / Taiwan dual path: what it costs

### 7.1 What is shared (free)

- **RTL, ISA, firmware, software**: identical. The same `ppc64le` binary runs on both chips. **[Inferred]** Only frequencies, voltages and memory initialisation settings differ (firmware parameters, not a different firmware).
- **Functional verification**: the cocotb / Verilator testbenches are shared.

### 7.2 What must be redone per option

| Item | Same TSMC process (Taiwan and ESMC) | Different foundry (TSMC Taiwan and GF 22FDX Dresden) |
| :-- | :-- | :-- |
| Physical design (synthesis, place and route, timing) | Little or no rework if the PDK is identical **[To verify]** | Fully redone: different cells, memories and rules |
| Physical blocks (memories, PLL, I/O, DDR PHY) | The same | Needed for each node; often licensed, few open equivalents |
| Mask set | Possibly transferable, otherwise a 2nd set (~$1M to $1.8M) **[To verify]** | A full 2nd set (~$1M to $1.5M at 22FDX) |
| Qualification (reliability, test, characterisation) | Partly redone | Fully redone |
| Fallback performance | Identical | Lower (~1 GHz at 22FDX versus 2.5 to 3.5 GHz at 7 nm) |
| Estimated extra cost **[Inferred]** | Low: qualification and, at worst, a 2nd mask set | A 2nd physical-design project: about 30 to 50% of the first one's design cost, plus masks |

### 7.3 What can be done now at almost no cost **[Inferred]**

1. **Technology-independent RTL**: no foundry-specific cell or memory in the RTL, only "wrappers" (memories, clocks, I/O) swapped per node.
2. **A multi-PDK design flow**: IHP SG13G2 (open) as a permanent reference, plus one commercial node. OpenROAD and LibreLane already handle several PDKs.
3. **Standard internal interfaces**: BoW for the chiplet link, documented memory and bus interfaces.
4. **Keep the European node "warm"**: regularly fabricate a European test chip (IHP, then 22FDX), even when the high-performance version comes from Taiwan, so the fallback stays truly available.

### 7.4 Caveat for the mission **[Inferred]**

Open RTL alone does not guarantee that the fabricated chip matches it: a foundry, European or not, could in theory alter the layout. Known countermeasures are inspecting sampled chips (imaging, reverse engineering) and cross-checking between two foundries. The dual path helps here too: two chips from two foundries with identical behaviour are harder to tamper with. Methods and costs remain to be studied. **[To verify]**

---

## 8. Corrections to estimates given in the discussion

| Estimate given on 5 December 2026 | Correction |
| :-- | :-- |
| IHP 130 nm: "a few hundred MHz" | **Tens of MHz** (40 to 100 MHz) with open tools and cells. Basilisk: 77 to 97 MHz. **[Verified for Basilisk, Inferred for Microwatt]** |
| GF 22 nm Dresden: "1 to 2 GHz" | **About 1 GHz** for Microwatt (0.6 to 1.2 GHz); 1.7 GHz is a measured maximum for a comparable core at high voltage. **[Inferred from a verified measurement]** |
| ESMC Dresden: 12–16 nm for 3 GHz | Processes confirmed (28/22 and 16/12 nm, production end 2027). 3 GHz is possible with an out-of-order core and professional-grade physical design; 2 to 2.5 GHz is more realistic for the project. **[Verified for processes, Inferred for frequency]** |
| "No fab in Europe below 7 nm" | Intel 3 is made in Ireland, but for Intel; GF is preparing a 7 nm-class FD-SOI in Dresden for 2028. For an outside customer, no accessible European node below 12 nm exists today. **[Verified / To verify for access]** |
| 5/3 nm masks: "tens of millions" | Masks: ~$6.5M at 5 nm, ~$15M at 3 nm; the complete project cost runs to tens of millions. **[Verified, publisher's estimate]** |

---

## 9. Proposed roadmap **[Inferred]**

| Step | Option | Content | Indicative budget (December 2026) |
| :-- | :-- | :-- | :-- |
| G0 | None | FPGA, portable RTL, multi-PDK flow | Volunteer work |
| G1 | IHP 130 nm, free programme | Blocks under 2 mm² (FPU, cache, BoW link) | €0 |
| G2 | IHP 130 nm, open-source shuttle | Full single-core Microwatt, 100% open and European, 40 to 100 MHz | €15,000 to €45,000 |
| G3 | GF 22FDX Dresden, shuttle | 2-core test chip, ~1 GHz | €130,000 to €180,000 |
| G4 | GF 22FDX Dresden (or TSMC 28 nm Taiwan), dedicated masks | 8-core chip at ~1 GHz for pre-orders | $1M to $1.5M in masks, plus design |
| G5 | TSMC 7 nm Taiwan, fallback ESMC 16/12 nm or GF FDX Fusion | Out-of-order core chiplet, 2.5 to 3.5 GHz | Several $M in masks; a project of tens of $M |

---

## 10. Open questions

- Exact conditions of IHP open-source shuttles (100 or 150 mm² cumulative area) and eligibility of an association.
- Small-project access to ESMC, and whether its processes are truly identical to TSMC Taiwan's (PDK, transferable masks).
- Outside-customer access to Intel 3 in Ireland.
- Manufacturing location of GF 12LP+.
- UCIe licensing terms versus CERN-OHL-S; status of BoW 2.x.
- Open physical blocks for 22FDX (memories, PLL, DDR PHY): none identified in this study.
- Microwatt's real area and frequency: to be measured by a synthesis run on the open IHP PDK, the first concrete and free action.

## Sources (read on 5 December 2026)

- [Europractice, 2026 shuttle schedule and prices](https://europractice-ic.com/schedules-prices-2026/)
- [IHP Open PDK (GitHub)](https://www.github.com/IHP-GmbH/IHP-Open-PDK)
- [Hackster: IHP free shuttle programme](https://www.hackster.io/news/ihp-offers-open-source-chip-designs-a-shot-at-a-free-130nm-bicmos-production-run-b88d98620be9)
- [Leibniz: IHP Open ADK, open chiplet design (July 2026)](https://www.leibniz-gemeinschaft.de/en/about-us/whats-new/news/forschungsnachrichten-single/newsdetails/offenes-chiplet-design)
- [Basilisk, ETH Zurich (arXiv 2406.15107, June 2024)](https://arxiv.org/html/2406.15107v1)
- [Zaruba and Benini, Ariane in 22FDX (arXiv 1904.05442, 2019)](https://arxiv.org/pdf/1904.05442)
- [Unite.AI: GlobalFoundries Dresden expansion and FDX Fusion (9 October 2026)](https://unite.ai/globalfoundries-tops-out-dresden-fab-expansion-and-unveils-fdx-fusion)
- [heise: GlobalFoundries invests €1.1bn in Dresden](https://heise.de/-10434816)
- [TrendForce: ESMC Dresden (20 November 2025)](https://www.trendforce.com/news/2025/11/20/news-tsmc-dresden-fab-reportedly-wraps-structural-build-eyes-equipment-move-in-in-2h26/)
- [Tom's Hardware: ESMC groundbreaking](https://www.tomshardware.com/tech-industry/tsmcs-joint-european-venture-esmc-breaks-ground-on-german-fab)
- [TrendForce: Intel 3 in Ireland (14 July 2026)](https://www.trendforce.com/news/2026/07/14/news-intel-pours-e5b-into-ireland-fab-doubling-down-on-intel-3-as-europes-most-advanced-chip-node/)
- [Tom's Hardware: Intel cancels Magdeburg and invests in Ireland](https://www.tomshardware.com/tech-industry/intel-commits-5-7-billion-to-ireland-one-year-after-cancelling-its-german-and-polish-fab-projects)
- [eeNews: ST-GlobalFoundries Crolles fab suspended (21 January 2025)](https://www.eenewseurope.com/fr/la-fab-st-glofo-prevue-a-crolles-ne-se-fera-pas/)
- [European Commission: FAMES pilot line inaugurated (January 2026)](https://digital-strategy.ec.europa.eu/en/news/fames-pilot-line-inaugurated-advance-ultra-low-power-semiconductors-europe)
- [Fraunhofer IIS: APECS pilot line starts (December 2024)](https://www.iis.fraunhofer.de/en/pr/2024/press_release_start_apecs_pilot_line.html)
- [Silicon Analysts: wafer pricing by node (2026)](https://siliconanalysts.com/data/wafer-pricing)
- [Silicon Analysts: tapeout cost guide for fabless start-ups (March 2026)](https://siliconanalysts.com/analysis/fabless-startup-tapeout-cost-guide)
- [TrendForce: TSMC 2 nm and 3 nm prices (8 October 2025)](https://www.trendforce.com/news/2025/10/08/news-tsmc-2nm-reportedly-up-10-20-far-below-rumored-50-3-7nm-to-rise-single-digit-in-2026/)
- [TrendForce: TSMC price increases planned for 2027 (22 July 2026)](https://www.trendforce.com/news/2026/07/22/news-tsmc-reportedly-plans-up-to-10-price-hikes-in-2027-with-extra-hpc-premiums-apple-nvidia-in-focus/)
- [eeNews: BoW specification (July 2022)](https://www.eenewseurope.com/en/open-source-chiplet-interconnect-spec-aims-for-composable-silicon)
- [OCP: BoW specification 2.0d](https://www.opencompute.org/documents/bow-specification-v2-0d-final-pdf/)
- [Legal500: chiplet standards and patents (August 2025)](https://www.legal500.com/intelligence/united-states/intellectual-property/the-chiplet-shift-evolving-interface-standards-and-commercial-ecosystems)
