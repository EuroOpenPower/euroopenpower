# CPU OpenPOWER

*[English version](README.md)*

La base du CPU est **Microwatt** (ADR-012), © IBM Corp. 2019, sous licence CC-BY 4.0.

Ses sources sont dans le fork du projet, https://github.com/EuroOpenPower/microwatt. Elles ne sont pas copiées ici : FuseSoC les récupère au commit figé dans [`fusesoc.conf`](../../fusesoc.conf). Un sous-module Git est impossible, car ce dépôt utilise SHA-256 et Microwatt SHA-1 (voir ADR-013).

```sh
pip install fusesoc          # FuseSoC >= 2.0
fusesoc library update       # récupère Microwatt (et A2O) dans fusesoc_libraries/
fusesoc core list | grep microwatt
```

Pour passer à une version plus récente de Microwatt, changer `sync-version` dans `fusesoc.conf` par une pull request. Les modifications de Microwatt lui-même se font dans le fork `EuroOpenPower/microwatt`.

## A2O : référence pour le cœur dans le désordre

Le cœur IBM **A2O** (© IBM Corp. 2020, Apache 2.0 modifiée par IBM) est aussi récupéré par FuseSoC, depuis le fork https://github.com/EuroOpenPower/a2o, dans `fusesoc_libraries/a2o/`. Ce n'est **pas** un cœur actif (ADR-012). Il sert à deux choses :

* **Référence pour l'exécution dans le désordre :** faire évoluer Microwatt vers un cœur dans le désordre (ou concevoir ce cœur en parallèle, derrière les mêmes interfaces, selon ADR-012), en s'inspirant de la façon dont A2O le réalise.
* **Source d'optimisations pour Microwatt**, s'il y en a à reprendre : prédiction de branchement, caches, unités d'exécution, etc.

Attention : A2O implémente la Power ISA 2.07 Book III-E (version embarquée), pas la 3.1 visée par le projet. Toute reprise doit être vérifiée contre ADR-004 (ISA stricte). Tout fichier qui en dérive garde la mention d'IBM (`NOTICE.md`). A2O ne fournit ni fichier `.core` pour FuseSoC ni sous-module Git. Son dossier `dev/build/litex/build/` contient des rapports et fichiers de projet générés par Vivado (en-têtes de l'outil Xilinx), pas des blocs IP.

Le RTL propre au projet (intégration multicœur, caches L2/L3 cohérents, unité VMX/VSX) sera placé dans ce dossier.
