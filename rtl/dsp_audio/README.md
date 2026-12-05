# Audio DSP (PULP)

*[Version française](README.fr.md)*

The audio DSP is based on **PULP** (ADR-017): CV32E40P RISC-V cores with the open Xpulp DSP extensions. The starting point is **PULPissimo** (single-core PULP platform), © ETH Zurich and University of Bologna, Solderpad 0.51 licence ([`LICENSES/SHL-0.51.txt`](../../LICENSES/SHL-0.51.txt)).

## Fetching the sources

PULPissimo comes from the project fork, https://github.com/EuroOpenPower/pulpissimo, fetched by FuseSoC at the commit pinned in [`fusesoc.conf`](../../fusesoc.conf) (ADR-013): `fusesoc library update` places it in `fusesoc_libraries/pulpissimo/`.

**PULPissimo does not use FuseSoC for its own dependencies but [Bender](https://github.com/pulp-platform/bender)**, the PULP project's dependency manager. Its `Bender.yml` lists about 40 IP blocks (CV32E40P core, FPnew, uDMA peripherals, AXI, common_cells…), pinned to exact commits in `Bender.lock`. To fetch them:

```sh
cargo install bender                   # Bender from crates.io (needs Rust); avoid PULPissimo's "make checkout", which runs a curl | sh installer
cd fusesoc_libraries/pulpissimo
bender checkout                         # fetches the blocks pinned in Bender.lock into .bender/
```

**What this implies:**
* Two tools instead of one: FuseSoC for the top-level cores, Bender for PULP's blocks. Bender can export file lists for FuseSoC, Verilator or synthesis tools (`bender script`).
* The blocks stay pinned to exact commits (reproducible), but they come directly from pulp-platform's GitHub repositories, not from project forks. Forking the ones we modify (e.g. CV32E40P) can be done later.
* Their licences (mostly Solderpad 0.51 or Apache 2.0) must be inventoried before use, as was done for Vortex.
* The optional "proprietary verification IPs" (commercial SPI/I2C/I2S models in `target/sim/vip/`) must not be used (`CLAUDE.md`, rule 1).
* `bender checkout` has not been tested by the project yet.

Project-specific RTL (link with the CPU, audio interfaces to the DAC, link with the GPU) will live in this folder.
