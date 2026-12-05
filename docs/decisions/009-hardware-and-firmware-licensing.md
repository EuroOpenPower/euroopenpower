# ADR-009: Licensing – CERN-OHL-S-2.0 for Hardware, GPL v3 for Firmware

* **Date:** 2026-12-05
* **Status:** Proposed
* **Decided by:** not decided yet; direction proposed by Stephane (@bertauxx72). Excluding CERN-OHL-P is decided by Stephane (2026-12-05).
* **Written by:** Claude (AI assistant), at Stephane's request, from the 2026-12-05 discussions
* **Discussion:** to be filled in with the link of the pull request that accepts this ADR
* **Links:** Serves the mission stated in the index (no added closed code); complements ADR-008.

## 1. Context and Problem Statement
The repository's licences are currently inconsistent: `LICENSE` is GPL v3; `NOTICE.md` and `CONTRIBUTING.md` announce CERN-OHL-S-2.0 for hardware, without its text being present; `README.md` mentions CERN-OHL-P v2 for schematics. The project wants any manufacturer to be able to produce chips or boards from its designs, provided nothing closed is added.

## 2. Considered Options
* **Option A:** CERN-OHL-S-2.0 (strongly reciprocal) for hardware + GPL v3 for firmware.
* **Option B:** CERN-OHL-W-2.0 (weakly reciprocal) for hardware.
* **Option C:** CERN-OHL-P-2.0 (permissive) for hardware.

## 3. Proposed Decision
**Option A.**
* **Hardware** (CPU, GPU, DSP chip RTL, board schematics and layout): **CERN-OHL-S-2.0**.
* **Firmware** (code embedded in CPU, GPU, DSP, BMC, bootloaders) and tools: **GPL-3.0-or-later**.
* **Drivers:** under the licence required upstream (see uncertainties).

## 4. Rejected Alternatives and Why
* **CERN-OHL-P (permissive): firmly excluded by Stephane on 2026-12-05.** It would allow closed derivatives and reproduce the same problems as RISC-V (drift towards closed extensions and forks, see ADR-003).
* **CERN-OHL-W (weakly reciprocal):** it lets a manufacturer combine the design with closed blocks, which the project's mission wants to prevent.

## 5. Rationale and Consequences
* **Pros:** any derived chip or board must publish its design sources; GPL v3 also forbids firmware lock-down ("tivoization"), so users keep the right to replace it.
* **Trade-offs / Constraints:** some companies will avoid a strongly reciprocal licence. Once accepted, `LICENSE`, `NOTICE.md`, `README.md` and `CONTRIBUTING.md` must be harmonised and the CERN-OHL-S-2.0 text added to the repository.

## 6. Open Uncertainties
1. **"Available Components":** CERN-OHL-S-2.0 has an exception for "Available Components", allowing closed parts in a design if they are available and documented. It therefore **does not fully forbid** proprietary parts. The project must define what it accepts (e.g. the Ethernet PHY in ADR-007) and whether an extra rule is needed, e.g. in the trademark policy of `NOTICE.md`.
   * **Residual risk (identified with Stephane on 2026-12-05):** this exception could let a manufacturer embed a closed, commercially available IP block in a derived chip while still complying with the licence. The exact reach of the exception for an IP block inside a chip remains to be confirmed legally.
   * **Proposed safeguard (to be decided):** use of the project trademark is **free**, through a simple public self-declaration of compliance with the specification (modelled on the OSHWA certification, free as far as we know, to be checked). The specification covers the design of the CPU, GPU and DSP chips and of the motherboard. The association, holding the trademark, can revoke this right in case of violation. An explicit list of closed components tolerated on the board (Ethernet PHY, DRAM…) complements the specification; everything else is excluded.
   * **Rejected by Stephane (2026-12-05): paid certification for manufacturers.** Even at a low cost, it would amount to charging a licence fee, which the project wants to avoid.
2. **Linux drivers:** the Linux kernel is GPL-2.0-only, so an in-kernel driver cannot be GPL v3 only; it needs GPL-2.0-only or GPL-2.0-or-later, or a dual licence. Mesa drivers stay MIT (as `CONTRIBUTING.md` already states).
3. **OpenPOWER ISA licence:** check that the OpenPOWER Foundation's terms for implementing the Power ISA (licence and patent commitments) are compatible with distribution under CERN-OHL-S-2.0.
4. **Upstream Apache-2.0 components** (A2O, Vortex): check the Apache-2.0 + CERN-OHL-S-2.0 combination stated in `NOTICE.md`.
5. **Legal advice** recommended before accepting this ADR.
