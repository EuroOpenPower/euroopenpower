# CPU OpenPOWER

*[English version](README.md)*

La base du CPU est **Microwatt** (ADR-012), © IBM Corp. 2019, sous licence CC-BY 4.0.

Ses sources sont dans le fork du projet, https://github.com/EuroOpenPower/microwatt. Elles ne sont pas copiées ici : FuseSoC les récupère au commit figé dans [`fusesoc.conf`](../../fusesoc.conf). Un sous-module Git est impossible, car ce dépôt utilise SHA-256 et Microwatt SHA-1 (voir ADR-013).

```sh
pip install fusesoc          # FuseSoC >= 2.0
fusesoc library update       # récupère Microwatt dans fusesoc_libraries/microwatt/
fusesoc core list | grep microwatt
```

Pour passer à une version plus récente de Microwatt, changer `sync-version` dans `fusesoc.conf` par une pull request. Les modifications de Microwatt lui-même se font dans le fork `EuroOpenPower/microwatt`.

Le RTL propre au projet (intégration multicœur, caches L2/L3 cohérents, unité VMX/VSX) sera placé dans ce dossier.
