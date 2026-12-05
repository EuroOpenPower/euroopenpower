# ADR-003 : OpenPOWER plutôt que RISC-V comme jeu d'instructions du CPU

* **Date :** 2026-12-04
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après les échanges du 2026-12-04
* **Discussion :** échanges de conception du 2026-12-04 ; étude de faisabilité CPU : https://claude.ai/artifact/WeJjJ5wU88MpjQdrsPQVHk
* **Liens :** Détaille la justification du choix de l'ISA dans ADR-001.

## 1. Contexte et problème posé
Le projet doit choisir une architecture de jeu d'instructions (ISA) ouverte et libre de redevances pour le CPU principal. Les deux candidats ouverts crédibles en 64 bits sont RISC-V et OpenPOWER (Power ISA).

## 2. Options envisagées
* **Option A : RISC-V (RV64GC et extensions).**
* **Option B : OpenPOWER (Power ISA 3.1, ppc64le).**

## 3. Décision retenue
**Option B : OpenPOWER.**

## 4. Alternatives écartées et pourquoi
* **RISC-V :** l'écosystème dérive vers des extensions propres à chaque fabricant, parfois fermées ou payantes, ce qui recrée des silos logiciels incompatibles entre eux.

## 5. Justification et conséquences
* **Avantages :** OpenPOWER impose une norme commune ouverte, gérée par l'OpenPOWER Foundation ; le logiciel écrit pour la norme fonctionne sur toutes les implémentations conformes. Linux, GCC et LLVM prennent déjà en charge `ppc64le`.
* **Compromis / Contraintes :** l'écosystème matériel ouvert OpenPOWER (cœurs, outils, contributeurs) est plus petit que celui de RISC-V ; il faudra fédérer davantage de bénévoles.

## 6. Points incertains / à vérifier
Aucun sur le choix lui-même. Le cœur de départ (A2O retenu par ADR-001) est traité séparément.
