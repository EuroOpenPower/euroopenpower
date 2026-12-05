# CPU OpenPOWER

*[Version française](README.fr.md)*

The CPU base is **Microwatt** (ADR-012), © IBM Corp. 2019, licensed under CC-BY 4.0.

Its sources live in the project fork, https://github.com/EuroOpenPower/microwatt. They are not copied here: FuseSoC fetches them at the commit pinned in [`fusesoc.conf`](../../fusesoc.conf). A Git submodule is not possible because this repository uses SHA-256 and Microwatt uses SHA-1 (see ADR-013).

```sh
pip install fusesoc          # FuseSoC >= 2.0
fusesoc library update       # fetches Microwatt into fusesoc_libraries/microwatt/
fusesoc core list | grep microwatt
```

To move to a newer Microwatt version, change `sync-version` in `fusesoc.conf` in a pull request. Changes to Microwatt itself go to the fork `EuroOpenPower/microwatt`.

Project-specific RTL (multi-core integration, coherent L2/L3 caches, VMX/VSX unit) will live in this folder.
