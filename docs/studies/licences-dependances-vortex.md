# Inventaire des licences des dépendances de Vortex

*[English version](vortex-dependency-licences.md)* · Étude, pas une décision. Rédigée par Claude (assistant IA) à la demande de Xavier Bertaux, le 2026-12-05.

Inventaire fait sur le fork `EuroOpenPower/vortex`, au commit `672886f` figé dans `fusesoc.conf`. Les fichiers de licence ont été lus dans chaque dépôt. Ce n'est pas un avis juridique.

## En bref
* **Point bloquant : des fichiers propriétaires d'ARM sont présents dans Vortex.** Les dossiers `hw/syn/libs/cln28hpc/` et `hw/syn/libs/cln28hpm/` contiennent 127 fichiers (environ 108 Mo) marqués « CONFIDENTIAL AND PROPRIETARY SOFTWARE OF ARM PHYSICAL IP, INC. ». Ce sont des blocs mémoire générés pour la technologie TSMC 28 nm. Ils servent uniquement aux essais de synthèse de Vortex et ne sont pas nécessaires au projet, mais ils sont contraires à la règle « zéro blob propriétaire » (`CLAUDE.md`, ADR-011). Le fork du projet les redistribue aujourd'hui.
* **Licence manquante : cocogfx** (bibliothèque graphique en C++ de Blaise Tine, utilisée par les simulateurs). Elle n'a aucun fichier de licence, ce qui veut dire en droit « tous droits réservés ».
* **Tout le reste est sous licence permissive** (Apache 2.0, Solderpad 0.51, BSD-3, MIT), utilisable avec ADR-009 sous les mêmes réserves que Vortex lui-même (compatibilité Apache / CERN-OHL-S à confirmer juridiquement).

## Inventaire

| Élément | Rôle | Va dans la puce ? | Licence | Avec ADR-009 |
| :-- | :-- | :-- | :-- | :-- |
| Vortex (cœur) | GPU | Oui | Apache 2.0 | Accepté (ADR-009, ADR-010) |
| `third_party/cvfpu` (FPnew, ETH Zurich / OpenHW) | Unité flottante | Seulement en option `FPU_TYPE=FPNEW` ; par défaut, Vortex utilise sa propre FPU (`STD` pour l'ASIC) | Solderpad 0.51 (dérivée d'Apache 2.0) | Compatible, même réserve qu'Apache |
| ↳ `vendor/opene906` (division et racine T-Head E906) | Dans FPnew | Option FPNEW | Apache 2.0 | Compatible |
| ↳ `src/common_cells`, `src/fpu_div_sqrt_mvp` (PULP) | Dans FPnew | Option FPNEW | Solderpad 0.51 | Compatible, même réserve |
| ↳ `tb/flexfloat` | Banc de test | Non | Apache 2.0 | Compatible |
| `third_party/hardfloat` (Berkeley HardFloat) | Opérateurs flottants du TCU | Seulement en option `BHF` (par défaut : `TFR`) | BSD-3 (Université de Californie) | Compatible |
| `third_party/softfloat` (Berkeley SoftFloat 3e) | Simulateurs (C) | Non | BSD-3 | Compatible |
| `third_party/ramulator` (Ramulator 2, ETH / CMU) | Simulateur mémoire | Non | MIT | Compatible. Ses dépendances (spdlog, yaml-cpp) sont téléchargées à la compilation, licences non vérifiées |
| `third_party/cocogfx` | Simulateurs, outils graphiques | Non | **Aucune** | **À clarifier** avec l'auteur |
| `hw/rtl/afu/opae/` (Intel) | Interface carte FPGA Intel | Non (cible FPGA Intel seulement) | BSD-3 (Intel 2017) | Compatible |
| `hw/syn/xilinx/aved/` | Scripts Xilinx | Non | Apache 2.0 | Compatible |
| `hw/syn/libs/asap7` | Bibliothèque de cellules prédictive 7 nm (études) | Non | BSD-3 (Arizona State University) | Compatible |
| `hw/syn/libs/Nangate*` | Bibliothèques de cellules (études de synthèse) | Non | Licence Nangate Open Cell Library (marques réservées) | Non vérifiée en détail, sans usage prévu |
| `hw/syn/libs/cln28hpc`, `cln28hpm` | Blocs mémoire TSMC 28 nm (ARM Physical IP) | Non | **Propriétaire et confidentielle** | **Incompatible** |

## Recommandations
1. **Supprimer `hw/syn/libs/cln28hpc/` et `hw/syn/libs/cln28hpm/` du fork** par un commit, puis mettre à jour `sync-version` dans `fusesoc.conf`. Le projet vise d'autres technologies (IHP SG13G2, GF 22FDX), ces fichiers ne lui servent pas. Ils resteront dans l'historique du fork ; les en retirer complètement demande de réécrire cet historique (décision séparée).
   **Choix de Xavier Bertaux (2026-12-05) : ne rien faire pour l'instant.** Les fichiers restent dans le fork ; le projet s'engage à ne pas les utiliser.
2. **cocogfx :** demander à l'auteur (Blaise Tine, mainteneur de Vortex) d'ajouter une licence, ou ne pas utiliser les simulateurs qui en dépendent.
3. **FPU :** garder la FPU propre à Vortex (option par défaut) pour l'ASIC. Si FPnew est utilisé, ajouter la licence Solderpad 0.51 dans `LICENSES/` et les mentions dans `NOTICE.md`.
4. Vérifier les licences de spdlog et yaml-cpp avant de distribuer un simulateur compilé.

## Points incertains
* Le fait qu'un fichier ne soit pas utilisé par la configuration par défaut a été vérifié dans `VX_config.toml` (options `VX_CFG_FPU_TYPE` et type de TCU) ; d'autres configurations peuvent l'utiliser.
* La redistribution des fichiers ARM par des dépôts publics n'est pas analysée ici. Le plus sûr est de ne pas les garder.
