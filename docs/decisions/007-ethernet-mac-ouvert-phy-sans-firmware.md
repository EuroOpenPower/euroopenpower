# ADR-007 : RJ45 – MAC Ethernet ouvert dans la puce et PHY gigabit sans firmware

* **Date :** 2026-12-04
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après les échanges du 2026-12-04
* **Discussion :** échanges de conception du 2026-12-04 ; schéma d'architecture carte : https://claude.ai/artifact/1fBMaE2Y5Vzd5m3Lrn1j3m

## 1. Contexte et problème posé
La carte mère doit avoir un port Ethernet RJ45 sans composant à firmware fermé.

## 2. Options envisagées
* **Option A :** contrôleur Ethernet du commerce complet (souvent avec firmware binaire).
* **Option B :** MAC Ethernet ouvert dans la puce + PHY gigabit du commerce sans firmware.

## 3. Décision retenue
**Option B.**
* **MAC :** cœur ouvert intégré au SoC, candidats LiteEth ou verilog-ethernet.
* **PHY :** puce PHY gigabit du commerce qui fonctionne sans firmware, candidats TI DP83867 ou Microchip KSZ9031.

## 4. Alternatives écartées et pourquoi
* **Contrôleur complet du commerce :** firmware souvent fermé, contraire à la règle « zéro blob ».

## 5. Justification et conséquences
* **Avantages :** tout ce qui exécute du code ou contient de la logique numérique de haut niveau est ouvert ; le PHY n'est qu'une couche physique configurée par registres.
* **Compromis / Contraintes :** le PHY reste une puce commerciale non ouverte (comme tout composant analogique du marché). Le choix final entre les deux MAC et les deux PHY reste à faire.

## 6. Points incertains / à vérifier
* Licences : LiteEth (BSD) et verilog-ethernet (MIT) sont à confirmer et à vérifier compatibles avec CERN-OHL-S-2.0 avant intégration.
* Interface MAC–PHY (RGMII supposé), brochages et timings : à vérifier dans les fiches techniques des PHY.
* `docs/memory-map.md` ne contient pas encore de plage de registres pour le MAC Ethernet : à ajouter par une fiche dédiée.
