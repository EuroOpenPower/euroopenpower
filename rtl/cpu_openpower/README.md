# CPU OpenPOWER

*[Version française](README.fr.md)*

The CPU base is **Microwatt** (ADR-012), © IBM Corp. 2019, licensed under CC-BY 4.0.

Its sources live in the project fork, https://github.com/EuroOpenPower/microwatt. They are not copied here: FuseSoC fetches them at the commit pinned in [`fusesoc.conf`](../../fusesoc.conf). A Git submodule is not possible because this repository uses SHA-256 and Microwatt uses SHA-1 (see ADR-013).

```sh
pip install fusesoc          # FuseSoC >= 2.0
fusesoc library update       # fetches Microwatt (and A2O) into fusesoc_libraries/
fusesoc core list | grep microwatt
```

To move to a newer Microwatt version, change `sync-version` in `fusesoc.conf` in a pull request. Changes to Microwatt itself go to the fork `EuroOpenPower/microwatt`.

## A2O: reference for the out-of-order core

The IBM **A2O** core (© IBM Corp. 2020, IBM-modified Apache 2.0) is also fetched by FuseSoC, from the fork https://github.com/EuroOpenPower/a2o, into `fusesoc_libraries/a2o/`. It is **not** an active core (ADR-012). It serves two purposes:

* **Reference for out-of-order execution:** evolving Microwatt into an out-of-order core (or designing that core in parallel, behind the same interfaces, per ADR-012), drawing on how A2O does it.
* **Source of optimisations for Microwatt**, if any are worth reusing: branch prediction, caches, execution units, etc.

Caution: A2O implements Power ISA 2.07 Book III-E (embedded version), not the 3.1 targeted by the project. Anything reused must be checked against ADR-004 (strict ISA). Any file derived from it keeps IBM's attribution (`NOTICE.md`). A2O ships no FuseSoC `.core` file and no Git submodules. Its `dev/build/litex/build/` folder holds Vivado-generated reports and project files (Xilinx tool headers), not IP blocks.

Project-specific RTL (multi-core integration, coherent L2/L3 caches, VMX/VSX unit) will live in this folder.
