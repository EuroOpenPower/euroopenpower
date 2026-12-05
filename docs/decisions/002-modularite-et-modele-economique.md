# ADR-002 : Architecture modulaire (Carte Mère + SOM) et modèle économique de transition FPGA vers ASIC

* **Date :** 2026-12-04
* **Statut :** Accepté
* **Auteur(s) :** Xavier Bertaux (@bertauxx72), fondateur du projet

## 1. Décision retenue
1. **Découplage physique :** Une **Carte Mère porteuse** pérenne + un module enfichable **SOM v1 (FPGA)** évoluant vers un **SOM v2 (ASIC)** au brochage identique.
2. **Fabrication à la commande (*Build-to-Order*) :** Zéro stock, lancement uniquement sur précommandes couvrant 100 % des coûts.
3. **Crédit Pionnier :** Les acquéreurs du SOM v1 (FPGA) reçoivent un certificat nominatif donnant droit à une remise fixe et une allocation prioritaire sur le SOM v2 (ASIC), intégrée dans le seuil de financement de la campagne ASIC.
