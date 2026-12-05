# ADR-006 : GPU et DSP en puces séparées, chacune avec sa mémoire dédiée accessible par le CPU

* **Date :** 2026-12-04
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après les échanges du 2026-12-04
* **Discussion :** échanges de conception du 2026-12-04 ; schéma d'architecture carte : https://claude.ai/artifact/1fBMaE2Y5Vzd5m3Lrn1j3m
* **Liens :** Précise ADR-001 (sous-systèmes graphique et audio) et `docs/memory-map.md`.

## 1. Contexte et problème posé
ADR-001 fixe un GPU Vortex avec VRAM dédiée et un DSP audio avec SRAM dédiée, sans préciser leur découpage physique : intégrés au SoC du CPU ou puces distinctes sur la carte.

L'industrie fait aujourd'hui l'inverse : tout intégrer dans une seule puce (iGPU, traitement audio dans le CPU). Argument de Xavier Bertaux : même avec des mécanismes de qualité de service (QoS) sur les accès, un CPU 8 cœurs saturé par une compilation du noyau en `make -j16` dégrade forcément un iGPU ou le traitement sonore qui partagent ses ressources (caches, bande passante mémoire, budget thermique et énergétique). Des processeurs séparés, chacun dédié à sa tâche et avec sa propre mémoire, isolent ces traitements.

Ce choix reprend volontairement l'esprit des machines des débuts de la micro-informatique (stations Silicon Graphics, Commodore Amiga, Atari, Acorn Archimedes), bâties autour de coprocesseurs spécialisés, en le transposant au matériel d'aujourd'hui. Cette filiation est **purement architecturale** : le projet ne vise pas le rétro-gaming ni la rétro-informatique.

## 2. Options envisagées
* **Option A :** GPU et DSP intégrés dans la même puce que le CPU.
* **Option B :** GPU et DSP en puces séparées, soudées sur la carte mère, chacune avec sa propre mémoire.

## 3. Décision retenue
**Option B.**
* **GPU :** puce séparée soudée sur la carte, avec sa VRAM dédiée. Le CPU peut accéder à la VRAM, mais le GPU est prioritaire sur sa mémoire.
* **DSP :** puce séparée soudée sur la carte, avec une petite mémoire dédiée, accessible elle aussi par le CPU.
* Règle générale : la puce propriétaire d'une mémoire est prioritaire sur celle-ci.

## 4. Alternatives écartées et pourquoi
* **Tout dans une puce :** puce plus grosse et plus risquée à graver ; perte de l'isolation qui garantit le déterminisme audio et vidéo sous forte charge CPU (objectif du manifeste).

## 5. Justification et conséquences
* **Avantages :** isolation physique des domaines mémoire (cohérent avec `CONTRIBUTING.md`) ; chaque puce peut être conçue, validée et gravée séparément.
* **Compromis / Contraintes :** il faut un lien entre puces pour l'accès du CPU aux mémoires du GPU et du DSP, ce qui ajoute de la latence par rapport à une intégration sur la même puce.

## 6. Points incertains / à vérifier
* Le lien physique entre le CPU et le GPU / DSP n'est **pas choisi** (le schéma d'architecture évoque PCIe, non validé). `docs/memory-map.md` montre aujourd'hui la VRAM sur TileLink et la mémoire audio sur Wishbone : à réviser une fois le lien choisi.
* Les tailles de VRAM et de mémoire DSP de la cartographie mémoire restent celles d'ADR-001 / `memory-map.md` tant qu'aucune fiche ne les modifie.
