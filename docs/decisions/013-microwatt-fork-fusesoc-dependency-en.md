# ADR-013: Microwatt fork in the organisation, integrated as a FuseSoC dependency

* **Date:** 2026-12-05
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder (choice of SHA-256, fork request, agreement on FuseSoC on 2026-12-05)
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request
* **Links:** implements ADR-012 (Microwatt as CPU base); licences per ADR-009.

## 1. Context and problem
ADR-012 makes Microwatt the CPU base. On 2026-12-05 Xavier Bertaux created a fork in the organisation: https://github.com/EuroOpenPower/microwatt (`master` branch). He asked for this fork to be linked to the main repository as a Git submodule.

**Format choice:** Xavier Bertaux deliberately created the main repository in **SHA-256**, for security: SHA-1 is no longer considered safe since the public SHAttered collision (2017), and SHA-256 makes forging a commit far harder. This choice is kept.

**Technical obstacle:** the main repository uses Git's **SHA-256** object format, while Microwatt uses **SHA-1**. Git (version 2.43 tested) refuses to record a SHA-1 submodule in a SHA-256 repository ("does not have a commit checked out", then rejection of the `160000` entry because the hash has the wrong length). A submodule is therefore not possible while the two repositories use different formats.

## 2. Options considered
* **Option A:** **FuseSoC** dependency: the `fusesoc.conf` file, already used by the project, declares the fork as a Git library pinned to a specific commit.
* **Option B:** copy Microwatt's sources into `rtl/cpu_openpower/microwatt/`, with the upstream commit recorded in a file.
* **Option C:** recreate the main repository in SHA-1 so a submodule can be used.

## 3. Decision
**Option A.** Block added to `fusesoc.conf`:
```ini
[library.microwatt]
location = fusesoc_libraries/microwatt
sync-uri = https://github.com/EuroOpenPower/microwatt.git
sync-type = git
sync-version = f341bed306a9a7281bf65200df8cc1f0a002617d
auto-sync = true
```
`fusesoc library update` fetches the fork at that commit into `fusesoc_libraries/microwatt/` (a folder ignored by Git). Moving to a newer version means changing `sync-version` in a PR, which leaves a written record. FuseSoC then names the core `::microwatt:0`.

**Applied to Vortex (2026-12-05):** under the same rule, Xavier Bertaux created the fork https://github.com/EuroOpenPower/vortex (Apache 2.0 licence, GPU per ADR-010). It is declared in `fusesoc.conf` (`vortex` library), pinned to commit `672886f404654667195e55a7cc36a362dd925ff7`.

**Applied to A2O (2026-12-05):** Xavier Bertaux created the fork https://github.com/EuroOpenPower/a2o (IBM-modified Apache 2.0 licence). It is declared in `fusesoc.conf` (`a2o` library), pinned to commit `d8d9fb6a9967ee51398db03f10dea8f6fbd662be`. A2O is a **reference** for the future out-of-order core; it is **not** an active core of the project (ADR-012).

**Applied to PULPissimo (2026-12-05):** fork https://github.com/EuroOpenPower/pulpissimo (Solderpad 0.51, DSP per ADR-017), `pulpissimo` library pinned to `bfc3d9a1ef72443464509a22d948f0a6f5b65b4c`. **De facto exception:** its own dependencies are managed by the Bender tool (`Bender.lock`), not by FuseSoC. They stay pinned to exact commits, which respects the spirit of this ADR, but they are fetched directly from pulp-platform's repositories, not from project forks.

## 4. Rejected alternatives and why
* **Option B (copy):** it bloats the repository and cuts the link with Microwatt's history. Changes become hard to send back upstream.
* **Option C (back to SHA-1):** it requires rewriting the whole history and every merged PR. It also drops SHA-256, which is more collision-resistant than SHA-1.

## 5. Rationale and consequences
* **Benefits:** same effect as a submodule: a separate repository, a pinned version and a recorded update. FuseSoC is already the project's build tool, and Microwatt already ships its `microwatt.core` file.
* **General rule:** no submodule pointing to a SHA-1 repository. Every external dependency (cores, RTL libraries) is declared in `fusesoc.conf` and pinned to a commit.
* **Constraints:** `git clone --recursive` is not enough; run `fusesoc library update` (FuseSoC ≥ 2.0, tested with 2.4.7). Changes to Microwatt are made in the `EuroOpenPower/microwatt` fork, then the pinned commit is updated here.
* **Licence:** the fork's files keep their CC-BY 4.0 licence and their "© IBM Corp. 2019" notice (see `NOTICE.md`).

## 6. Uncertainties / to verify
* If Git's SHA-1/SHA-256 interoperability matures, a real submodule can be reconsidered.
* A FuseSoC dependency pinned to a SHA-1 hash is only as safe as SHA-1: reviewing what goes into the fork (fork PR reviews) remains important.
