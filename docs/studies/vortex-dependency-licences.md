# Vortex dependency licence inventory

*[Version française](licences-dependances-vortex.md)* · Study, not a decision. Written by Claude (AI assistant) at Xavier Bertaux's request, 2026-12-05.

Inventory taken on the `EuroOpenPower/vortex` fork, at commit `672886f` pinned in `fusesoc.conf`. Licence files were read in each repository. This is not legal advice.

## Summary
* **Blocking issue: Vortex contains ARM proprietary files.** The `hw/syn/libs/cln28hpc/` and `hw/syn/libs/cln28hpm/` folders hold 127 files (about 108 MB) marked "CONFIDENTIAL AND PROPRIETARY SOFTWARE OF ARM PHYSICAL IP, INC.". They are memory macros generated for TSMC 28 nm. Vortex only uses them for synthesis experiments and the project does not need them, but they break the "zero proprietary blob" rule (`CLAUDE.md`, ADR-011). The project fork currently redistributes them.
* **Missing licence: cocogfx** (C++ graphics library by Blaise Tine, used by the simulators). It has no licence file, which legally means "all rights reserved".
* **Everything else is permissively licensed** (Apache 2.0, Solderpad 0.51, BSD-3, MIT) and usable under ADR-009, with the same caveats as Vortex itself (Apache / CERN-OHL-S compatibility to be confirmed legally).

## Inventory

| Item | Role | Goes into the chip? | Licence | Under ADR-009 |
| :-- | :-- | :-- | :-- | :-- |
| Vortex (core) | GPU | Yes | Apache 2.0 | Accepted (ADR-009, ADR-010) |
| `third_party/cvfpu` (FPnew, ETH Zurich / OpenHW) | Floating-point unit | Only with `FPU_TYPE=FPNEW`; by default Vortex uses its own FPU (`STD` for ASIC) | Solderpad 0.51 (derived from Apache 2.0) | Compatible, same caveat as Apache |
| ↳ `vendor/opene906` (T-Head E906 div/sqrt) | Inside FPnew | FPNEW option | Apache 2.0 | Compatible |
| ↳ `src/common_cells`, `src/fpu_div_sqrt_mvp` (PULP) | Inside FPnew | FPNEW option | Solderpad 0.51 | Compatible, same caveat |
| ↳ `tb/flexfloat` | Testbench | No | Apache 2.0 | Compatible |
| `third_party/hardfloat` (Berkeley HardFloat) | TCU floating-point operators | Only with the `BHF` option (default: `TFR`) | BSD-3 (University of California) | Compatible |
| `third_party/softfloat` (Berkeley SoftFloat 3e) | Simulators (C) | No | BSD-3 | Compatible |
| `third_party/ramulator` (Ramulator 2, ETH / CMU) | Memory simulator | No | MIT | Compatible. Its dependencies (spdlog, yaml-cpp) are downloaded at build time, licences not checked |
| `third_party/cocogfx` | Simulators, graphics utilities | No | **None** | **To clarify** with the author |
| `hw/rtl/afu/opae/` (Intel) | Intel FPGA board interface | No (Intel FPGA target only) | BSD-3 (Intel 2017) | Compatible |
| `hw/syn/xilinx/aved/` | Xilinx scripts | No | Apache 2.0 | Compatible |
| `hw/syn/libs/asap7` | 7 nm predictive cell library (studies) | No | BSD-3 (Arizona State University) | Compatible |
| `hw/syn/libs/Nangate*` | Cell libraries (synthesis studies) | No | Nangate Open Cell Library licence (trademarks reserved) | Not checked in detail, no planned use |
| `hw/syn/libs/cln28hpc`, `cln28hpm` | TSMC 28 nm memory macros (ARM Physical IP) | No | **Proprietary and confidential** | **Incompatible** |

## Recommendations
1. **Remove `hw/syn/libs/cln28hpc/` and `hw/syn/libs/cln28hpm/` from the fork** in a commit, then update `sync-version` in `fusesoc.conf`. The project targets other processes (IHP SG13G2, GF 22FDX) and does not need these files. They will remain in the fork's history; removing them entirely requires rewriting that history (a separate decision).
   **Xavier Bertaux's choice (2026-12-05): do nothing for now.** The files stay in the fork; the project commits to not using them.
2. **cocogfx:** ask the author (Blaise Tine, Vortex maintainer) to add a licence, or do not use the simulators that depend on it.
3. **FPU:** keep Vortex's own FPU (the default) for the ASIC. If FPnew is used, add the Solderpad 0.51 licence to `LICENSES/` and the notices to `NOTICE.md`.
4. Check the spdlog and yaml-cpp licences before distributing a built simulator.

## Uncertainties
* Whether a file is unused in the default configuration was checked in `VX_config.toml` (`VX_CFG_FPU_TYPE` and TCU type options); other configurations may use it.
* Redistribution of the ARM files by public repositories is not analysed here. The safest course is not to keep them.
