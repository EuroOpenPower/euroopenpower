# Manifeste : Pour le retour de l'ordinateur personnel ouvert, déterministe et créatif

## Le constat
L'industrie actuelle des semi-conducteurs concentre ses efforts sur les serveurs IA, délaissant les stations de travail grand public et créatives. Par ailleurs, l'écosystème RISC-V souffre d'extensions propriétaires fragmentées, tandis que les PC monolithiques modernes ont perdu le déterminisme matériel (une compilation `make -j16` suffit à provoquer des décrochages audio).

## Notre vision : une station de travail OpenPOWER moderne
* **CPU OpenPOWER 64-bit (`ppc64le`) :** Cluster multicœur *Out-of-Order* partant du cœur libre **Microwatt** pour la première puce, avec un cœur *Out-of-Order* conçu en parallèle (voir ADR-012), visant la conformité Power ISA 3.1 LCS (avec unités vectorielles VSX) et 3 GHz en ASIC.
* **DSP Audio matériel dédié :** Inspiré du Motorola DSP56000, isolé du bus principal (cœur **Microwatt** + accélérateurs MAC/FFT + SRAM dédiée *Audio Chip RAM*) pour une latence < 1 ms sans décrochage.
* **GPU intégré avec mémoire partagée « Chip RAM » :** Basé sur **Vortex** (Mesa/Vulkan), soudé sur la carte mère avec sa VRAM directement adressable par le CPU.
* **Approche modulaire (Carte Mère + SOM) et fabrication à la commande (*Build-to-Order*).**

Consultez `CONTRIBUTING.md`, `docs/memory-map.md` et `docs/decisions/` pour rejoindre le collectif.

## Licences
* **Matériel** (RTL des puces, schémas, circuits imprimés) : **CERN-OHL-S-2.0**. La CERN-OHL-P, permissive, est exclue.
* **Firmwares, chargeurs d'amorçage et outils** : **GPL-3.0-or-later**. Pilotes du noyau Linux : GPL-2.0 comme l'impose le noyau ; pilotes Mesa : MIT.
* **Cœurs tiers** conservés sous leur licence d'origine : Microwatt sous CC-BY-4.0, IBM A2O/A2I sous Apache-2.0 modifiée par IBM, Vortex sous Apache-2.0.

Voir `LICENSE`, `LICENSES/`, `NOTICE.md` et la fiche de décision ADR-009 dans `docs/decisions/`.
