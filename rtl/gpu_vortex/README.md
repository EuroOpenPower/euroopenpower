# GPU Vortex

*[Version française](README.fr.md)*

The GPU is based on **Vortex** (ADR-010), © Georgia Tech Research Corporation, licensed under Apache 2.0.

Its sources live in the project fork, https://github.com/EuroOpenPower/vortex. They are not copied here: FuseSoC fetches them at the commit pinned in [`fusesoc.conf`](../../fusesoc.conf) (ADR-013: no Git submodule, because this repository uses SHA-256).

```sh
pip install fusesoc                     # FuseSoC >= 2.0
fusesoc library update                  # fetches Vortex into fusesoc_libraries/vortex/
git -C fusesoc_libraries/vortex submodule update --init --recursive   # Vortex's own third_party/ dependencies
```

**Known limits (to do):**
* Vortex ships no FuseSoC `.core` file: FuseSoC fetches the sources, but a `.core` file describing the RTL must still be written in this folder before FuseSoC can build it.
* Vortex has its own Git submodules (`third_party/`: cvfpu, HardFloat, Berkeley SoftFloat, Ramulator 2, cocogfx). FuseSoC does not fetch them (checked with FuseSoC 2.4.7), hence the extra command above. Their licences must be checked and listed in `NOTICE.md` before use.

To move to a newer Vortex version, change `sync-version` in `fusesoc.conf` in a pull request. Changes to Vortex itself go to the fork `EuroOpenPower/vortex`. Project-specific RTL (VRAM controller, CPU link, command ring) will live in this folder.
