# Feasibility Study: OpenPOWER ISA 3.1 CPU, 8 Cores, 3.0 GHz

> **Study document, not a decision.** This text gathers assumptions, estimates and lines of work. The project's decisions live in [`docs/decisions/`](../decisions/README.md); where they differ, the ADRs prevail (for example, ADR-001 picks A2O as the starting core, while this study recommends Microwatt for the prototype).
>
> Source: working document of 4 December 2026, written by Claude (AI assistant) for Xavier Bertaux ([online version, French](https://claude.ai/artifact/WeJjJ5wU88MpjQdrsPQVHk)), translated and copied here on 5 December 2026. *Version française : [etude-faisabilite-cpu.md](etude-faisabilite-cpu.md).*

## Summary and Verdict

A fully open 8-core OpenPOWER CPU is feasible, but not at 3.0 GHz with today's open tools and PDKs. With an open PDK (130 to 180 nm), the realistic target is 50 to 200 MHz per core. Reaching 3.0 GHz requires an advanced node (7 nm or below) under NDA, millions of euros of masks and an experienced design team.

- **No open core implements the full ISA 3.1 today.** Microwatt is the best starting point (ISA 3.0, Linux, multi-core, already taped out in 130 nm), but it lacks vector support (VMX/VSX) and out-of-order execution.
- **The most solid path to a real chip**: prototype on FPGA, tape out a test chip on an open PDK, then aim for a commercial node for performance, with RTL that stays open.
- **3.0 GHz should be treated as a long-term goal**, not as a requirement for the first chip.

## Working Assumptions

These assumptions shape the whole study. Each must be confirmed by Xavier Bertaux.

- **H1, final target**: a real fabricated chip (ASIC). The FPGA is a validation bench before final tapeout. *Confirmed by Xavier Bertaux on 4 December 2026 (see ADR-005).*
- **H2, "open hardware"**: RTL, design scripts and board are published under a free licence. A proprietary PDK for the final chip remains acceptable, as for other open projects taped out on commercial nodes. *To be confirmed.*
- **H3, software**: the chip must run ppc64le Linux. Mainstream distributions require POWER8 level with vector (VMX/VSX), which weighs heavily on the choice of core. *To be confirmed.*
- **H4, budget and team**: an enthusiast or small-team project, without a multi-million budget at the start. *To be confirmed.*
- **H5, unsourced figures**: orders of magnitude marked "approximate" come from general knowledge and must be re-checked before any purchasing decision.
- **H6, strict ISA**: the CPU stays strictly within the OpenPOWER ISA approved by the OpenPOWER Foundation, with no custom instructions and no use of the sandbox space. Non-standard extensions (such as Libre-SOC's SVP64) are therefore excluded. *Confirmed by Xavier Bertaux on 4 December 2026 (see ADR-004).*
- **H7, caches**: coherent L2 and L3 caches are mandatory (Xavier Bertaux's requirement of 5 December 2026). Sizes and organisation proposed in the Caches section, *to be confirmed.*

## Comparison of Open OpenPOWER Cores

Microwatt is the recommended starting point: it is the only maintained open core that boots Linux, supports multiple cores and has already been taped out.

| Core | ISA | Architecture | Known frequency | Status in 2026 | Relevance for this project |
| --- | --- | --- | --- | --- | --- |
| [Microwatt](https://en.wikipedia.org/wiki/OpenPOWER_Microwatt) | 3.0, 64-bit | In-order, pipelined, FPU, MMU without hypervisor, no vector | ~100 MHz on FPGA (approximate) | Active. Multi-core via the NCPUS option ([Talospace](https://talospace.com/2025/01/microwatt-goes-multiprocessor.html)). Chips taped out for the [Microwatt Design Challenge](https://www.linuxfoundation.org/press/openpower-foundation-and-chipfoundry-announce-winners-of-the-microwatt-design-challenge-advancing-open-source-power-hardware) (December 2025) | High: basis for the prototype and first chip |
| [A2O](https://github.com/OpenPOWERFoundation/a2o) | 2.07, Book III-E (embedded) | Out-of-order, 2 threads | 50 MHz on FPGA; IBM estimate 2.3 GHz in 45 nm and 2.4 to 3.9 GHz in 7 nm | Not very active. Nearly fills a large FPGA with a single thread; does not boot Linux according to the repository | Medium: source of ideas for a fast core, but ISA must be upgraded (3.0 then 3.1) |
| [A2I](https://en.wikipedia.org/wiki/IBM_A2) | 2.06 | In-order, 4-way SMT | 1.6 GHz in 45 nm (Blue Gene/Q, 18 cores) | Archived | Low: old ISA, designed as IBM semi-custom |
| [Libre-SOC](https://www.tomshardware.com/news/libre-soc-releases-first-non-ibm-openpower-chip-in-decade) | 3.0B (+ own SVP64 extensions) | In-order, test chip | Not published | Test chip in TSMC 180 nm (2021). Current activity to be checked | Low: its SVP64 extensions fall outside the approved ISA (H6) |

Key point: none of these cores implements ISA 3.1. ISA 3.1 defines compliancy subsets; the smallest (SFFS, scalar fixed-point and floating-point, no vector) is reachable starting from Microwatt. The "Linux" subset requires VMX/VSX, i.e. several person-years of work (approximate).

## FPGA vs. ASIC

The FPGA is essential to validate the design; the ASIC is essential for performance. They follow each other, they don't compete.

| Criterion | FPGA | ASIC on open PDK (130–180 nm) | ASIC on commercial node (22 nm to 5 nm) |
| --- | --- | --- | --- |
| Frequency of a Microwatt-class core | ~50–150 MHz | ~50–200 MHz | ~0.8–3 GHz depending on node and design |
| Realistic core count | 1 to 8 (8 on a large Virtex UltraScale+) | 1 to 2 per test chip, limited area | 8 and more |
| Entry cost (approximate) | €100 to €10,000 per board | A few thousand to ~€15,000 per shuttle slot | From ~€100,000 (22 nm shuttle) to over €10M (7 nm and below masks) |
| Fixing a bug | Re-synthesis in a few hours | New tapeout, 6 to 12 months | New tapeout, very expensive |
| Full openness | Open tools on Lattice ECP5; proprietary tools on large AMD FPGAs | Total: open PDK, tools and RTL | Open RTL, PDK under NDA |

Recommendation: multi-core prototype on FPGA, then a first test chip on an open PDK to master the design flow, before any commitment to a commercial node.

## Process Nodes and Open PDKs

The three available open PDKs top out at 130–180 nm, with standard cells and automated tools that cannot approach a gigahertz. They are perfect for a first test chip, not for the final chip.

| PDK | Node | Access and cost | Notes |
| --- | --- | --- | --- |
| [GF180MCU via wafer.space](https://www.crowdsupply.com/wafer-space/gf180mcu-run-3) | 180 nm | $7,000 to $8,000 for 1,000 chips of 20 mm² (run 3, dates not published) | Cheapest per chip. LibreLane flow provided |
| SkyWater SKY130 (ChipFoundry shuttles, formerly Efabless) | 130 nm | ~$10,000 to $15,000 per project (approximate) | Microwatt already ported. Largest ecosystem |
| [IHP SG13G2](https://www.github.com/IHP-GmbH/IHP-Open-PDK) | 130 nm BiCMOS | Academic shuttles and [Tiny Tapeout](https://tinytapeout.com/news/ihp-pdk-partnership/) | 1.2 V logic, 7 metal layers. Cell library still limited, PDK marked "preview" by IHP |
| Commercial nodes (GF 22FDX, TSMC 28/16/7 nm…) | 22 to 5 nm | MPW shuttles via Europractice or brokers; PDK under NDA | Only path to the gigahertz. RTL can stay open, the physical layout cannot |

For Europe, going through Europractice or IHP is simplest for a research or non-profit project (to be checked against Xavier Bertaux's legal status).

## Realism of the 3.0 GHz Target

3.0 GHz is not realistic for a first open chip; it is only reachable at 7 nm or below, with a core designed for it. Frequency depends on three factors at once: the node, pipeline depth, and design style (automated or manual).

| Scenario | Node | Core | Realistic frequency |
| --- | --- | --- | --- |
| Open test chip | 130–180 nm, open PDK | Microwatt, automated OpenROAD/LibreLane flow | 50–200 MHz (approximate) |
| Intermediate chip | 22–28 nm commercial | Optimised Microwatt or new core, automated flow | 0.8–1.5 GHz (approximate) |
| High-performance chip | 7 nm and below | Long-pipeline out-of-order core, upgraded A2O-like | 2.4–3.9 GHz per [IBM's A2O 7 nm estimate](https://github.com/OpenPOWERFoundation/a2o) |

Reference points: IBM targets 2.3 GHz for A2O in 45 nm, but with semi-custom design by an experienced team. Blue Gene/Q, in 45 nm with the A2I core, ran at 1.6 GHz ([IBM A2](https://en.wikipedia.org/wiki/IBM_A2)). Commercial processors exceeded 3 GHz in 130 nm around 2002, but with fully manual design and very long pipelines, out of reach of an open flow.

Another constraint: 8 cores at 3.0 GHz draw several tens of watts (approximate), which requires server-grade power delivery and cooling on the motherboard.

## L2, L3 Caches and Multi-Core Coherence

No open OpenPOWER core provides coherent L2 or L3 today: it is a block to integrate, and the shortest path is to reuse OpenPiton's P-Mesh system rather than design it from scratch.

**What exists on the OpenPOWER side**

- **Microwatt**: private L1 instruction and data caches per core. The L1 data cache is write-through and snoops all memory writes, which provides coherence for small SMP ([Libre-SOC list, January 2022](https://lists.libre-soc.org/pipermail/libre-soc-dev/2022-January/004410.html)). This mechanism saturates beyond a few cores: it will not hold for 8 cores at high frequency.
- **A2O**: the published repository contains the core and its L1s; the L2 caches of the original IBM chips were not opened (to be checked in the repository).

**Reusable open projects**

| Project | Hierarchy | Protocol | Core attachment | Relevance for this project |
| --- | --- | --- | --- | --- |
| [OpenPiton P-Mesh](https://carrv.github.io/2019/papers/carrv2019_paper_12.pdf) | Core L1, private L1.5, distributed sliced shared L2 with directory | Directory-based MESI, 3 networks-on-chip | TRI interface designed for write-through L1s (Microwatt's case), or AXI adapter | High: already used with SPARC and RISC-V without touching the core. BSD, Apache 2.0, Solderpad licences |
| [BlackParrot BedRock](https://arxiv.org/pdf/2505.00962) | L1, memory-side sliced L2, CCE directory | MSI to MOESIF family, no transient states | Tied to BlackParrot, needs adapting | Medium: good study base, tested from 1 to 16 cores on FPGA |
| LiteX L2 cache | A simple shared L2 in front of DRAM | No inter-core coherence | Wishbone bus, already used by Microwatt | FPGA prototype only |

OpenTitan has no multi-core hierarchy and is not useful here.

**Proposed architecture (assumption H7, to be validated)**

- **L1**: per core, 32 KB instruction and 32 KB data, kept write-through for TRI compatibility.
- **L2**: private per core, inclusive, 256 to 512 KB (the role of P-Mesh's L1.5).
- **L3**: shared by the 8 cores, split into 8 slices with a MESI directory, 4 to 16 MB in total.
- **Atomics**: Power ISA lwarx/stwcx. instructions are close to RISC-V's LR/SC, already handled by P-Mesh in the L1.5. Power's weak memory model is compatible with this scheme, but barriers (sync, lwsync, eieio) must be checked one by one.

Limit: on a 130–180 nm open PDK, a multi-megabyte L3 does not fit in a shuttle's area. The first test chip will only have L1s and a small L2; the full L3 comes with the commercial node.

## FPGA Validation Platform

An 8-core CPU with L1, L2 and L3 fits on a large FPGA such as the Virtex UltraScale+ VU9P, at around 50 to 100 MHz. Most figures in this section are estimates to be confirmed by a first synthesis.

**Estimated resources (approximate)**

- **One Microwatt core with FPU and MMU**: about 15,000 to 25,000 LUTs.
- **One P-Mesh tile (private L1.5/L2, L3 slice with directory, network-on-chip routers)**: about 30,000 to 40,000 additional LUTs.
- **Total for 8 tiles + DDR4 controller + peripherals**: about 500,000 to 600,000 LUTs, i.e. half a VU9P (about 1.18 million LUTs).
- **L3 in on-chip memory**: the VU9P offers about 270 Mbit of UltraRAM (about 33 MB raw). An 8 to 16 MB L3 fits for data, with tags and directory in BRAM.
- **Expected frequency**: 50 to 100 MHz for the full system. For comparison, Microwatt alone runs at 25–55 MHz on small FPGAs with open tools ([Libre-SOC list, February 2022](https://lists.libre-soc.org/pipermail/libre-soc-dev/2022-February/004435.html)). This is enough to validate the logic and boot Linux, not to measure final performance.

**Candidate boards**

| Board | FPGA | Tested configuration | Toolchain | Price (approximate) |
| --- | --- | --- | --- | --- |
| ULX3S or Versa ECP5 board | Lattice ECP5 45k–85k | 1 core, L1 only | Open (Yosys, nextpnr) | €150 to €400 |
| Digilent Genesys 2 | Kintex-7 325T | 1 to 2 P-Mesh tiles ([OpenPiton](https://www.github.com/therbom/openpiton) fits 2 Ariane tiles) | Free Vivado; partial open tools (F4PGA, openXC7) | €1,000 to €1,500 |
| AMD VCU118 | Virtex UltraScale+ VU9P | 4 to 8 tiles + L3 | Vivado, board-locked licence (to be checked) | €8,000 to €10,000 |
| AMD Alveo U250 (PCIe card) | Virtex UltraScale+ VU13P | 8 tiles with headroom | Vivado | €8,000 to €10,000 |
| VU19P board (HiTech Global, etc.) | Virtex UltraScale+ VU19P | 8 tiles and more, or several partial chips | Vivado, Enterprise licence | Over €30,000 |

Recommendation: develop the core on an ECP5 board with the open toolchain, then validate the full 8-core system on a VCU118 or Alveo U250. No open toolchain targets Virtex UltraScale+ yet; Vivado remains unavoidable for this step, which does not prevent the RTL from staying open.

## Fabrication Costing and Volume Effect

The pre-order model works: from about 10,000 chips, mask cost becomes a minor part of a chip's price, whatever the node. Shared shuttles (MPW) serve prototypes; production uses a dedicated mask set.

**Shared shuttles for prototypes (2026 prices)**

| Offer | Node | Price | Notes |
| --- | --- | --- | --- |
| [wafer.space GF180MCU](https://www.crowdsupply.com/wafer-space/gf180mcu-run-3) | 180 nm, open PDK | $7,000 to $8,000 for 1,000 chips of 20 mm² | By far the cheapest for a 1-core test chip |
| [Europractice, IHP SG13G2 open-source offer](https://europractice-ic.com/schedules-prices-2026/) | 130 nm, open PDK, Germany | €2,800/mm² (condition tied to a cumulative area of over 100 mm², to be clarified) | European manufacturer, relevant for sovereignty |
| [Europractice, IHP SG13G2 standard MPW](https://europractice-ic.com/schedules-prices-2026/) | 130 nm | €6,205 to €7,300/mm², minimum 0.8 mm² | 4 shuttles in 2026 (May, July, September, December) |
| [Europractice, GlobalFoundries 22FDX](https://europractice-ic.com/schedules-prices-2026/) | 22 nm FD-SOI, Dresden | €16,200 to €17,820/mm², minimum 4 mm² | Made in Germany, PDK under NDA, 8 shuttles in 2026 |
| [Europractice, TSMC 28 nm](https://europractice-ic.com/schedules-prices-2026/) | 28 nm | About €8,500 to €10,600 for 1 mm² (mini@sic) | PDK under NDA, 8 shuttles in 2026 |

A shuttle only delivers a few dozen chips: taping out an 80 mm² 8-core CPU on the IHP shuttle would cost about €220,000 to €580,000 for a handful of samples. Beyond prototypes, a dedicated mask set is cheaper.

**Full mask set per node** (industry estimates, [Silicon Analysts, August 2026](https://siliconanalysts.com/guide/foundry-engagement))

| Node | Mask set | Wafer price |
| --- | --- | --- |
| 130 nm | ~$150,000 | ~$1,800 |
| 65 nm | $300,000 to $500,000 | ~$2,500 |
| 40 nm | $500,000 to $800,000 | ~$3,000 |
| 28 nm | $800,000 to $1,500,000 | ~$3,000 |
| 16/12 nm | $2M to $3M | ~$4,500 |
| 7 nm | $3M to $5M | ~$9,500 |

**Unit cost by volume (estimate, in dollars)**

Assumptions: 8-core chip of 80 mm² in 130 nm (no real L3), 50 mm² in 28 nm and 70 mm² in 7 nm (with L3); yield of 70%, 85% and 80%; packaging and test of $5, $20 and $30 per chip. Masks at the middle of the ranges above.

| Node | Silicon per chip | 1,000 chips | 10,000 chips | 100,000 chips |
| --- | --- | --- | --- | --- |
| 130 nm (IHP, open PDK) | ~$8 | ~$165 | ~$30 | ~$15 |
| 28 nm | ~$3 | ~$1,220 | ~$145 | ~$35 |
| 7 nm | ~$13 | ~$4,040 | ~$445 | ~$85 |

These figures only cover fabrication. Fixed design costs must be added: design-tool licences for commercial nodes, interface blocks (DDR4/DDR5 controllers, PCIe) that don't exist in open form at these nodes, and verification. At 7 nm, these costs often exceed the mask cost (estimate).

Access conditions: TSMC only works directly above about 1,000 wafers per year; below that, an intermediary is needed (Europractice or an approved design centre), available from 1 to 25 wafers. For a first pre-order volume, IHP's 130 nm is the only node where everything stays open and European; GlobalFoundries' 22FDX in Dresden is the next European step.

## Proposed Roadmap

Five stages, each validated before moving to the next. Durations are rough estimates for a small team.

1. **FPGA prototype (6 to 12 months)**: single-core Microwatt on ECP5, then 4 to 8 cores with P-Mesh and L3 on VCU118 or Alveo U250, Linux booting, bus to DDR memory and simple peripherals. Exit criterion: stable multi-core Linux.
2. **Move to ISA 3.1 (12 to 24 months, in parallel)**: prefixed instructions and other 3.1 additions to target the SFFS subset, then VMX/VSX if standard Linux is required (H3). Criterion: passing the OpenPOWER Foundation compliance tests.
3. **First test chip (6 to 12 months)**: 1 core on GF180 or SKY130, about $7,000 to $15,000. Goal: master the open flow, not performance.
4. **Intermediate 8-core chip**: 22–28 nm node, target around 1 GHz, budget in the order of a few hundred thousand euros (approximate). Requires partners (university, foundation, industry).
5. **High-performance 3.0 GHz chip**: 7 nm node or below, out-of-order core. A multi-million-euro, multi-year project.

## Open Questions for Xavier Bertaux

- [ ] Is a proprietary PDK (under NDA) acceptable for the final chip, if the RTL and board stay open? (H2)
- [ ] Must a standard ppc64le Linux distribution (Debian, Fedora) run, which requires VMX/VSX vector support? (H3)
- [ ] What budget and team are conceivable, and is there a potential partner (university, association, company)? (H4)
- [ ] Is 3.0 GHz a requirement or a long-term goal? Would a first chip around 1 GHz be acceptable?
- [ ] Which FPGA board do you already have, or what budget to buy one?
- [ ] Are the proposed cache sizes (private L2 256–512 KB per core, shared L3 4–16 MB) acceptable, or do you have a reference in mind? (H7)

## Sources

Pages consulted on 4 December 2026.

- [OpenPOWER Microwatt, Wikipedia](https://en.wikipedia.org/wiki/OpenPOWER_Microwatt)
- [Microwatt goes multiprocessor, Talospace](https://talospace.com/2025/01/microwatt-goes-multiprocessor.html)
- [Microwatt Design Challenge, Linux Foundation (December 2025)](https://www.linuxfoundation.org/press/openpower-foundation-and-chipfoundry-announce-winners-of-the-microwatt-design-challenge-advancing-open-source-power-hardware)
- [A2O repository, OpenPOWER Foundation](https://github.com/OpenPOWERFoundation/a2o)
- [A Deep Dive into A2I and A2O, OpenPOWER Foundation](https://openpower.foundation/blog/a-deep-dive-into-a2i-and-a2o)
- [IBM A2, Wikipedia](https://en.wikipedia.org/wiki/IBM_A2)
- [Libre-SOC, Tom's Hardware (July 2021)](https://www.tomshardware.com/news/libre-soc-releases-first-non-ibm-openpower-chip-in-decade)
- [IHP Open PDK SG13G2](https://www.github.com/IHP-GmbH/IHP-Open-PDK)
- [wafer.space GF180MCU Run 3, Crowd Supply](https://www.crowdsupply.com/wafer-space/gf180mcu-run-3)
- [Microwatt L1 cache snoop idea for future SMP, Libre-SOC list](https://lists.libre-soc.org/pipermail/libre-soc-dev/2022-January/004410.html)
- [OpenPiton + Ariane and P-Mesh, CARRV 2019](https://carrv.github.io/2019/papers/carrv2019_paper_12.pdf)
- [The Open-Source BlackParrot-BedRock Cache Coherence System, arXiv](https://arxiv.org/pdf/2505.00962)
- [Libre-SOC, FPGAs progress (February 2022)](https://lists.libre-soc.org/pipermail/libre-soc-dev/2022-February/004435.html)
- [OpenPiton, supported FPGA boards](https://www.github.com/therbom/openpiton)
- [Europractice, 2026 shuttle prices and schedule](https://europractice-ic.com/schedules-prices-2026/)
- [Silicon Analysts, Foundry Engagement Guide (August 2026)](https://siliconanalysts.com/guide/foundry-engagement)
