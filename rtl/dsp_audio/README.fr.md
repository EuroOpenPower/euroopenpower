# DSP audio (PULP)

*[English version](README.md)*

Le DSP audio est basé sur **PULP** (ADR-017) : cœurs RISC-V CV32E40P avec les extensions DSP ouvertes Xpulp. Le point de départ est **PULPissimo** (plateforme PULP à un cœur), © ETH Zurich et université de Bologne, licence Solderpad 0.51 ([`LICENSES/SHL-0.51.txt`](../../LICENSES/SHL-0.51.txt)).

## Récupérer les sources

PULPissimo vient du fork du projet, https://github.com/EuroOpenPower/pulpissimo, récupéré par FuseSoC au commit figé dans [`fusesoc.conf`](../../fusesoc.conf) (ADR-013) : `fusesoc library update` le place dans `fusesoc_libraries/pulpissimo/`.

**PULPissimo n'utilise pas FuseSoC pour ses propres dépendances, mais [Bender](https://github.com/pulp-platform/bender)**, le gestionnaire de dépendances du projet PULP. Son `Bender.yml` liste une quarantaine de blocs IP (cœur CV32E40P, FPnew, périphériques uDMA, AXI, common_cells…), figés sur des commits précis dans `Bender.lock`. Pour les récupérer :

```sh
cargo install bender                   # Bender depuis crates.io (demande Rust) ; éviter le « make checkout » de PULPissimo, qui lance un installateur curl | sh
cd fusesoc_libraries/pulpissimo
bender checkout                         # récupère les blocs figés dans Bender.lock dans .bender/
```

**Ce que cela implique :**
* Deux outils au lieu d'un : FuseSoC pour les cœurs de premier niveau, Bender pour les blocs PULP. Bender peut exporter des listes de fichiers pour FuseSoC, Verilator ou les outils de synthèse (`bender script`).
* Les blocs restent figés sur des commits précis (reproductible), mais ils viennent directement des dépôts GitHub de pulp-platform, pas de forks du projet. On pourra forker plus tard ceux que l'on modifie (par exemple CV32E40P).
* Leurs licences (surtout Solderpad 0.51 ou Apache 2.0) sont à inventorier avant usage, comme pour Vortex.
* Les « IP de vérification propriétaires » facultatives (modèles commerciaux SPI/I2C/I2S dans `target/sim/vip/`) ne doivent pas être utilisées (`CLAUDE.md`, règle 1).
* `bender checkout` n'a pas encore été testé par le projet.

Le RTL propre au projet (lien avec le CPU, interfaces audio vers le DAC, lien avec le GPU) sera placé dans ce dossier.
