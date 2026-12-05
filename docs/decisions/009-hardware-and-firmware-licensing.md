# ADR-009: Licensing – CERN-OHL-S-2.0 for Hardware, GPL v3 for Firmware

* **Date:** 2026-12-05
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder, on 2026-12-05 (CERN-OHL-P exclusion decided the same day). The legal reservations in section 6 remain to be cleared.
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the 2026-12-05 discussions
* **Discussion:** https://github.com/EuroOpenPower/euroopenpower/pull/2 (Apache 2.0 texts), then the licence harmonisation pull request
* **Links:** Serves the mission stated in the index (no added closed code); complements ADR-008.

## 1. Context and Problem Statement
The repository's licences are currently inconsistent: `LICENSE` is GPL v3; `NOTICE.md` and `CONTRIBUTING.md` announce CERN-OHL-S-2.0 for hardware, without its text being present; `README.md` mentions CERN-OHL-P v2 for schematics. The project wants any manufacturer to be able to produce chips or boards from its designs, provided nothing closed is added.

## 2. Considered Options
* **Option A:** CERN-OHL-S-2.0 (strongly reciprocal) for hardware + GPL v3 for firmware.
* **Option B:** CERN-OHL-W-2.0 (weakly reciprocal) for hardware.
* **Option C:** CERN-OHL-P-2.0 (permissive) for hardware.

## 3. Decision
**Option A.**
* **Hardware** (CPU, GPU, DSP chip RTL, board schematics and layout): **CERN-OHL-S-2.0**.
* **Firmware** (code embedded in CPU, GPU, DSP, BMC, bootloaders) and tools: **GPL-3.0-or-later**.
* **Drivers:** under the licence required upstream (see uncertainties).
* **Third-party Apache 2.0 components (requested by Xavier Bertaux on 2026-12-05):** the Apache 2.0 licence, the original licence of the cores released by IBM and of Vortex, is kept. Files derived from A2O, A2I or Vortex keep their original copyright and Apache 2.0 notices; the project's new contributions are under CERN-OHL-S-2.0 (hardware) or GPL v3 (firmware). Texts are in `LICENSES/`: `Apache-2.0.txt` and `LicenseRef-IBM-A2-Apache-2.0-modified.txt` (IBM's modified version for A2O and A2I: patent licence extended to physical chips, ISA rights deferred to the Power ISA EULA). Attributions are in `NOTICE.md`.

## 4. Rejected Alternatives and Why
* **CERN-OHL-P (permissive): firmly excluded by Xavier Bertaux on 2026-12-05.** It would allow closed derivatives and reproduce the same problems as RISC-V (drift towards closed extensions and forks, see ADR-003).
* **CERN-OHL-W (weakly reciprocal):** it lets a manufacturer combine the design with closed blocks, which the project's mission wants to prevent.

## 5. Rationale and Consequences
* **Pros:** any derived chip or board must publish its design sources; GPL v3 also forbids firmware lock-down ("tivoization"), so users keep the right to replace it.
* **Trade-offs / Constraints:** some companies will avoid a strongly reciprocal licence. Once accepted, `LICENSE`, `NOTICE.md`, `README.md` and `CONTRIBUTING.md` must be harmonised and the CERN-OHL-S-2.0 text added to the repository.

## 6. Open Uncertainties
1. **"Available Components":** CERN-OHL-S-2.0 has an exception for "Available Components", allowing closed parts in a design if they are available and documented. It therefore **does not fully forbid** proprietary parts. The project must define what it accepts (e.g. the Ethernet PHY in ADR-007) and whether an extra rule is needed, e.g. in the trademark policy of `NOTICE.md`.
   * **Residual risk (identified with Xavier Bertaux on 2026-12-05):** this exception could let a manufacturer embed a closed, commercially available IP block in a derived chip while still complying with the licence. The exact reach of the exception for an IP block inside a chip remains to be confirmed legally.
   * **Proposed safeguard (to be decided):** use of the project trademark is **free**, through a simple public self-declaration of compliance with the specification (modelled on the OSHWA certification, free as far as we know, to be checked). The specification covers the design of the CPU, GPU and DSP chips and of the motherboard. The association, holding the trademark, can revoke this right in case of violation. An explicit list of closed components tolerated on the board (Ethernet PHY, DRAM…) complements the specification; everything else is excluded.
   * **Rejected by Xavier Bertaux (2026-12-05): paid certification for manufacturers.** Even at a low cost, it would amount to charging a licence fee, which the project wants to avoid.
2. **Linux drivers:** the Linux kernel is GPL-2.0-only, so an in-kernel driver cannot be GPL v3 only; it needs GPL-2.0-only or GPL-2.0-or-later, or a dual licence. Mesa drivers stay MIT (as `CONTRIBUTING.md` already states).
3. **OpenPOWER ISA patents (raised by Xavier Bertaux, checked on 2026-12-05):** the CPU derives from IBM's A2I/A2O cores. Their repositories are under the **Apache 2.0 licence** (for A2O, a modified version extending the patent grant to physical chips and deferring ISA-specific rights to the Power ISA EULA). The OpenPOWER Foundation's Power ISA EULA grants a royalty-free patent licence to make and sell chips **only if they are Power Compliant** with an ISA compliancy subset. Anyone building our CPU would therefore only get the patent rights by staying ISA-compliant.
   * **Nuance:** this guarantees **compliance**, not **openness**. A compliant chip can stay closed (like IBM's commercial POWER processors), and the EULA allows custom extensions that the project forbids itself (ADR-004). Hence a double protection: OpenPOWER patents for compliance, CERN-OHL-S-2.0 for openness.
   * **Does not cover the GPU or DSP:** Vortex is Apache 2.0 and its cores execute the **RISC-V** instruction set (RV32/RV64); the OpenPOWER EULA does not apply. The DSP has no chosen base yet. For these two chips, only the project's licence protects openness.
   * To re-read in the current official EULA (the version consulted is the 2020 final draft): https://openpower.foundation/blog/final-draft-of-the-power-isa-eula-released/
4. **Apache 2.0 compatibility (preliminary reading, to be confirmed legally):**
   * **With GPL v3: one-way compatible.** According to the Free Software Foundation, Apache 2.0 code can be included in a whole distributed under GPL v3, but GPL v3 code cannot be redistributed under Apache 2.0. Apache 2.0 is, however, **incompatible with GPL v2 only**: this matters for Linux kernel drivers (point 2).
   * **With CERN-OHL-S-2.0:** the combination stated in `NOTICE.md` ("Apache-2.0 AND CERN-OHL-S-2.0") assumes original parts stay under Apache 2.0 with their notices, and the derived whole is distributed under CERN-OHL-S-2.0. No official compatibility statement between these two licences was found: to be confirmed.
   * **IBM's modified version (A2O, A2I):** it adds terms to Apache 2.0 (patents extended to chips, ISA rights excluded in favour of the Power ISA EULA). Its compatibility with GPL v3 and CERN-OHL-S-2.0 is not established by the analyses published for standard Apache 2.0: to be checked first, since the CPU derives from A2O.
5. **Legal advice** recommended before accepting this ADR.
