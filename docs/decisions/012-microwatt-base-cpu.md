# ADR-012 : Microwatt comme base du CPU, cœur dans le désordre conçu en parallèle

* **Date :** 2026-12-05
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après les échanges du 2026-12-05
* **Discussion :** échanges de conception du 2026-12-05 ; étude CPU : [`docs/studies/etude-faisabilite-cpu.md`](../studies/etude-faisabilite-cpu.md)
* **Liens :** **Remplace le point 1 d'ADR-001** (cœur de départ IBM A2O) ; le reste d'ADR-001 reste valable. Respecte ADR-004 (ISA stricte) et ADR-005 (ASIC, FPGA pour valider) ; licences selon ADR-009.

## 1. Contexte et problème posé
ADR-001 retenait le cœur IBM A2O (exécution dans le désordre) comme base du CPU. L'étude CPU recommande au contraire Microwatt pour le prototype et la première puce. Xavier Bertaux craignait de faire tout un travail sur un cœur à exécution dans l'ordre, puis de devoir tout refaire sur un cœur à exécution dans le désordre.

## 2. Options envisagées
* **Option A :** partir d'A2O, comme prévu par ADR-001.
* **Option B :** partir de Microwatt pour la première puce, et concevoir en parallèle un cœur dans le désordre derrière les mêmes interfaces.

## 3. Décision retenue
**Option B.**
* **Première puce : Microwatt** (licence CC-BY 4.0, © IBM 2019).
* **À faire dans Microwatt :** d'abord la conformité complète au sous-ensemble **SFFS de la Power ISA 3.1** (instructions préfixées et autres ajouts 3.1), puis une **unité vectorielle VMX/VSX conçue comme un bloc séparé et réutilisable**.
* **Cœur dans le désordre :** conçu en parallèle, derrière des **interfaces communes** (bus, caches, interruptions, MMU, débogage), en s'inspirant d'A2O. Il devient pertinent à partir d'un nœud d'environ 28 nm ; il remplacera Microwatt sans changer le reste du SoC.

## 4. Alternatives écartées et pourquoi
* **A2O comme base :** il implémente la Power ISA 2.07 Book III-E (version embarquée), pas la 3.x ; il remplit presque un gros FPGA avec un seul thread et ne démarre pas Linux d'après son dépôt. Estimation issue des échanges : 18 à 36 mois de travail avant de démarrer Linux.

## 5. Justification et conséquences
* **Avantages :** la crainte de « tout refaire » est limitée. Selon l'estimation discutée, 60 à 70 % de l'effort se situe hors du cœur (caches L2/L3 et cohérence, interconnexion, contrôleurs mémoire et E/S, interruptions, IOMMU, firmware, pilotes, vérification) et sera réutilisé tel quel avec le futur cœur. L'unité vectorielle, conçue comme bloc séparé, est elle aussi réutilisable. Microwatt démarre déjà Linux, gère le multicœur et a déjà été gravé.
* **Compromis / Contraintes :** deux cœurs à maintenir pendant un temps ; la discipline des interfaces communes doit être tenue dès le début. La première puce restera à basse fréquence (voir l'étude CPU).
* **À mettre à jour :** les mentions d'A2O comme base dans `README.md`, `README.fr.md`, `NOTICE.md`, `CONTRIBUTING.md` et `docs/memory-map.md` (fait avec cette fiche). Sur décision de Xavier Bertaux (2026-12-05), le dossier `rtl/cpu_a2o/` est renommé `rtl/cpu_openpower/` et le salon `#cpu-openpower-a2o` du kit de lancement devient `#cpu-openpower`, des noms valables pour les deux cœurs.

## 6. Points incertains / à vérifier
* Les chiffres « 60 à 70 % » et « 18 à 36 mois » sont des estimations issues des échanges, non mesurées.
* **Licence CC-BY 4.0 de Microwatt :** licence permissive avec attribution. Creative Commons la déclare compatible à sens unique avec la GPL v3 ; aucune déclaration officielle de compatibilité avec la CERN-OHL-S-2.0 n'a été trouvée, à confirmer avec les autres réserves juridiques d'ADR-009. CC-BY ne contient pas de licence de brevets : les droits sur l'ISA viennent de l'EULA Power ISA (voir ADR-009).
* Le contenu exact du sous-ensemble SFFS de la Power ISA 3.1 doit être vérifié dans le texte officiel (voir ADR-004).
