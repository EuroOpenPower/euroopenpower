# Contributing to EuroOpenPower

Thank you for your interest in building a truly open, auditable, and user-sovereign hardware architecture. 

Before submitting any hardware design (HDL/PCB), firmware, or software patch, please carefully read our **Architectural Charter** and **Legal Certification** requirements below.

---

## 1. Strict Adherence to the Architectural Line

Every contribution is reviewed by the **Technical Architecture Committee (TAC)**. Pull requests will be **immediately rejected** if they violate any of the core principles of the project:

1. **No Proprietary Dependencies:** No closed-source IP blocks, binary blobs, encrypted bitstreams, or vendor-locked primitives are permitted.
2. **Strict Memory Domain Isolation:** The OpenPOWER CPU subsystem and the Vortex 3D GPU subsystem must remain physically and logically isolated with their own dedicated memory controllers. Contributions introducing shared/unified memory contention are not accepted.
3. **No Scope Creep (No AI/NPU Bloat):** Silicon and FPGA logic resources are strictly dedicated to general-purpose computing (OpenPOWER CPU, Microwatt-based per ADR-012) and real-time 3D graphics (Vortex). Do not submit neural network accelerators, tensor cores, or telemetry blocks.
4. **Full Reproducibility:** All HDL code (Verilog/SystemVerilog/VHDL) must simulate cleanly using open-source tools (e.g., Verilator, GHDL) and synthesize cleanly with open-source toolchains (e.g., Yosys/nextpnr) where supported.

---

## 2. Outbound Licensing Rules

By submitting a contribution to this repository, you agree that your work will be distributed under the project's Copyleft licenses:
* **Hardware Designs (RTL, Schematics, PCB Layouts):** `CERN-OHL-S-2.0` (Strongly Reciprocal).
* **Low-Level Firmware & Bootloaders:** `GPL-3.0-or-later`.
* **Kernel & Mesa Upstream Patches:** `GPL-2.0-only` or `MIT` (matching upstream requirements).
* **Third-party upstream code** (Microwatt, IBM A2O/A2I, Vortex): files derived from it **keep their original copyright and licence notices** (CC-BY-4.0 for Microwatt, IBM's modified Apache-2.0 for A2O/A2I, Apache-2.0 for Vortex); your own additions follow the licences above.
* **Never relicense GPL code under Apache-2.0**, and never combine Apache-2.0 code into a GPL-2.0-only work (the two are incompatible).

Licence texts are in `LICENSES/`; the full rules and their rationale are in `docs/decisions/` ADR-009.

All new files must include valid **SPDX License Headers** at the top of the file.

---

## 3. Developer Certificate of Origin (DCO 1.1)

To ensure the legal integrity of our codebase and protect the project against third-party patent or copyright claims, **every commit must be signed off** using the `git commit -s` command.

By adding a `Signed-off-by:` line to your commit message, you legally certify that you agree to the following **Developer Certificate of Origin (Version 1.1)**:

```text
Developer Certificate of Origin
Version 1.1

Copyright (C) 2004, 2006 The Linux Foundation and its contributors.

Everyone is permitted to copy and distribute verbatim copies of this
license document, but changing it is not allowed.

Developer's Certificate of Origin 1.1

By making a contribution to this project, I certify that:

(a) The contribution was created in whole or in part by me and I
    have the right to submit it under the open source license
    indicated in the file; or

(b) The contribution is based upon previous work that, to the best
    of my knowledge, is covered under an appropriate open source
    license and I have the right under that license to submit that
    work with modifications, whether created in whole or in part
    by me, under the same open source license (unless I am
    permitted to submit under a different license), as indicated
    in the file; or

(c) The contribution was provided directly to me by some other
    person who certified (a), (b) or (c) and I have not modified
    it.

(d) I understand and agree that this project and the contribution
    are public and that a record of the contribution (including all
    personal information I submit with it, including my sign-off) is
    maintained indefinitely and may be redistributed consistent with
    this project or the open source license(s) involved.
```

### How to Sign Off Your Commits

Configure your real name and email in Git (pseudonyms are not accepted for legal sign-off):

```bash
git config --global user.name "First Name Last Name"
git config --global user.email "your.email@example.com"
```

Then use the `-s` flag when committing:

```bash
git commit -s -m "cpu/cache: implement MESI coherency state transitions for L2"
```

This will automatically append the required line to your commit message:
`Signed-off-by: First Name Last Name <your.email@example.com>`

