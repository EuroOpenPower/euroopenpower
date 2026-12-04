# AI Assistant Directives (CLAUDE.md / AGENTS.md)

This repository hosts an open-source hardware architecture study (**OpenPOWER 64-bit `ppc64le`**, dedicated hardware audio DSP, and on-board **Vortex** GPU with shared "Chip RAM").

## Strict Rules
1. **Zero Proprietary Blobs:** Never suggest closed-source IP cores, non-free binary firmwares, or undocumented proprietary ISA extensions.
2. **Respect Hardware Contracts:** All generated code (C, C++, Verilog, VHDL, Python) must strictly adhere to the physical address ranges defined in `docs/memory-map.md` and the architectural choices recorded in `docs/decisions/`.
3. **Mandatory Verification:** Never treat RTL code (Verilog/VHDL) as valid without writing and running its unit testbench (`sim/cocotb/` or `sim/verilator/`).
4. **Software Target:** All host CPU software must target `powerpc64le-linux-gnu` (64-bit Little-Endian) and comply with **Power ISA 3.1 LCS (Linux Compliancy Subset)**.
5. **Transparency & Rigor:** When uncertain about hardware timings, pinouts, or ISA edge cases, explicitly flag the uncertainty instead of guessing.
