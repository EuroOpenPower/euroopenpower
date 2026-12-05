# ADR-005 : Cible finale ASIC, le FPGA sert de validation avant gravure

* **Date :** 2026-12-04
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après les échanges du 2026-12-04
* **Discussion :** échanges de conception du 2026-12-04 ; étude de faisabilité CPU : https://claude.ai/artifact/WeJjJ5wU88MpjQdrsPQVHk
* **Liens :** Cohérent avec ADR-002 (SOM v1 FPGA puis SOM v2 ASIC).

## 1. Contexte et problème posé
Un SoC ouvert peut rester sur FPGA ou viser une puce gravée. Les objectifs de performance du projet (8 cœurs, 3 GHz) sont hors de portée d'un FPGA.

## 2. Options envisagées
* **Option A :** produit final sur FPGA.
* **Option B :** produit final en ASIC, FPGA uniquement pour la validation.

## 3. Décision retenue
**Option B.** La cible est une vraie puce gravée (ASIC). Le FPGA sert à valider la conception avant la gravure définitive.

## 4. Alternatives écartées et pourquoi
* **FPGA comme produit final :** fréquences et densité très inférieures à la cible, coût unitaire élevé, et chaîne de synthèse souvent dépendante d'outils propriétaires des fabricants de FPGA.

## 5. Justification et conséquences
* **Avantages :** permet d'atteindre la cible de performance à terme et de produire une puce entièrement auditable.
* **Compromis / Contraintes :** le RTL doit rester synthétisable en ASIC (pas de primitives propres à un FPGA dans le cœur du design, ou alors isolées derrière une couche d'abstraction). Chaque bloc passe par simulation, puis FPGA, avant gravure. Le coût d'une gravure impose le modèle de précommande d'ADR-002.

## 6. Points incertains / à vérifier
Le nœud de gravure, le fondeur et le PDK (idéalement ouvert) ne sont pas choisis. Atteindre 3 GHz dépendra fortement du nœud retenu : cette cible n'est pas validée.
