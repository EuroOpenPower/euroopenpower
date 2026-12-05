# Registre des décisions d'architecture (ADR)

*English summary below.*

Ce dossier garde une **trace écrite de chaque décision** prise sur le projet EuroOpenPower : ce qui a été décidé, pourquoi, quelles alternatives ont été écartées, **qui a décidé** et quand. Une fiche par décision, en français et en anglais.

## Mission du projet

Selon Xavier Bertaux, fondateur du projet : les dirigeants européens revendiquent l'indépendance numérique, mais des datacenters dits souverains construits sur des machines conçues hors de l'Union européenne, et fonctionnant sur des services comme AWS ou des moteurs d'IA non européens, ne sont pas réellement indépendants. EuroOpenPower veut offrir une base matérielle entièrement ouverte et auditable, conçue en Europe, pour une vraie souveraineté numérique. Chaque décision de ce registre doit servir cet objectif.

* **Contributions hors Union européenne :** elles sont bienvenues, mais ne doivent jamais modifier le cahier des charges d'origine. En particulier, aucune porte dérobée (*backdoor*) n'est admise, ni dans les firmwares ni ailleurs.
* **Un marché grand public délaissé :** les grands fabricants (NVIDIA et d'autres) s'orientent presque exclusivement vers l'IA, plus rentable, et délaissent le marché des cartes graphiques, au détriment des utilisateurs qui ont fait leur succès pendant des années. Le projet ne s'oppose pas à l'IA en soi ; il vise à redonner aux utilisateurs un matériel conçu pour eux.
* **Garantir l'avenir du GPU :** vu l'orientation actuelle du marché, rien ne garantit qu'il restera dans quelques années des fabricants intéressés par les cartes graphiques. Un GPU ouvert, lui, restera disponible. Tout fabricant pourra produire des cartes sur cette base, à condition de respecter la licence, qui doit interdire tout ajout de code fermé : c'est bénéfique pour les utilisateurs.

## Index

| N° | Décision | Statut | Décidé par | Date | FR | EN |
| :-- | :-- | :-- | :-- | :-- | :-- | :-- |
| 001 | Architecture globale (CPU OpenPOWER A2O, DSP audio, GPU Vortex, mémoire partagée) | Accepté (point 1 remplacé par ADR-012) | Xavier Bertaux (@bertauxx72) | 2026-12-04 | [FR](001-architecture-globale.md) | [EN](001-global-architecture.md) |
| 002 | Modularité (carte mère + SOM) et modèle économique FPGA → ASIC | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-04 | [FR](002-modularite-et-modele-economique.md) | [EN](002-modularity-and-economic-model.md) |
| 003 | OpenPOWER plutôt que RISC-V | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-04 | [FR](003-openpower-plutot-que-riscv.md) | [EN](003-openpower-over-riscv.md) |
| 004 | ISA OpenPOWER approuvée uniquement, aucune instruction maison | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-04 | [FR](004-isa-stricte-sans-extension.md) | [EN](004-strict-isa-no-custom-extensions.md) |
| 005 | Cible finale ASIC, FPGA pour la validation | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-04 | [FR](005-cible-asic-validation-fpga.md) | [EN](005-asic-target-fpga-validation.md) |
| 006 | GPU et DSP en puces séparées avec mémoire dédiée accessible par le CPU | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-04 | [FR](006-gpu-dsp-puces-separees.md) | [EN](006-gpu-dsp-separate-chips.md) |
| 007 | RJ45 : MAC Ethernet ouvert + PHY gigabit sans firmware | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-04 | [FR](007-ethernet-mac-ouvert-phy-sans-firmware.md) | [EN](007-ethernet-open-mac-firmware-free-phy.md) |
| 008 | Ouverture totale avant performance, sans contrainte de temps | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-04 | [FR](008-ouverture-avant-performance.md) | [EN](008-openness-over-performance.md) |
| 009 | Licences : CERN-OHL-S-2.0 pour le matériel, GPL v3 pour les firmwares, Apache 2.0 conservée pour A2O/A2I/Vortex | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-05 | [FR](009-licences-materiel-et-firmware.md) | [EN](009-hardware-and-firmware-licensing.md) |
| 010 | GPU basé sur Vortex (cœurs RISC-V) pour le moment, sans extension fermée | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-05 | [FR](010-gpu-vortex-riscv.md) | [EN](010-gpu-vortex-riscv-en.md) |
| 011 | Aucun contrôleur à ROM ou firmware fermé sur la carte | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-05 | [FR](011-aucun-controleur-a-firmware-ferme.md) | [EN](011-no-closed-firmware-controllers.md) |
| 012 | Microwatt comme base du CPU, cœur dans le désordre conçu en parallèle (remplace le point 1 d'ADR-001) | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-05 | [FR](012-microwatt-base-cpu.md) | [EN](012-microwatt-cpu-base-en.md) |
| 013 | Forks de Microwatt, Vortex, A2O et PULPissimo dans l'organisation, intégrés comme dépendances FuseSoC (dépôt en SHA-256 pour la sécurité, donc pas de sous-module SHA-1) | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-05 | [FR](013-microwatt-fork-dependance-fusesoc.md) | [EN](013-microwatt-fork-fusesoc-dependency-en.md) |
| 014 | Pas de multitude de ports d'extension, plateforme matérielle fixe (vise les slots PCI/PCIe ; USB, DisplayPort, Ethernet, M.2 SSD et Wi-Fi hors règle) | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-05 | [FR](014-peu-de-ports-extension.md) | [EN](014-few-expansion-ports-en.md) |
| 015 | Tout composant fermé toléré doit avoir un pilote intégré au noyau Linux officiel (compatibilité avec les distributions) | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-05 | [FR](015-composants-fermes-pilote-linux-integre.md) | [EN](015-closed-components-mainline-linux-driver-en.md) |
| 016 | API du GPU : normes ouvertes OpenCL et Vulkan, CUDA en compatibilité optionnelle | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-05 | [FR](016-api-gpu-normes-ouvertes.md) | [EN](016-gpu-apis-open-standards-en.md) |
| 017 | DSP audio basé sur PULP (RISC-V CV32E40P avec extensions Xpulp ouvertes), au lieu d'un cœur DSP56300 écrit en salle blanche | Accepté | Xavier Bertaux (@bertauxx72) | 2026-12-05 | [FR](017-dsp-base-pulp.md) | [EN](017-dsp-based-on-pulp-en.md) |

Les documents d'étude (hypothèses, non des décisions) sont dans [`docs/studies/`](../studies/README.md).

## Sujets ouverts (pas encore décidés)

Ces sujets sont à l'étude. Ils deviendront des fiches quand une décision sera prise.

* **Wi-Fi à firmware libre :** AR9271 (1x1, 150 Mbit/s) ou AR7010 + AR9280/AR9287 (2x2, 300 Mbit/s) en USB, ou openwifi sur SDR/FPGA.
* **Bluetooth 5.1 / 5.4 :** solution ouverte à trouver.
* **Lien physique CPU ↔ GPU / DSP :** voir ADR-006 (PCIe évoqué, non validé).
* **Plage de registres du MAC Ethernet** dans `docs/memory-map.md` : voir ADR-007.
* **Structure juridique et gouvernance :** piste de Xavier Bertaux (2026-12-04) : créer une association loi 1901 à but non lucratif en France, puis, si le projet grandit, passer sur un statut équivalent en Suisse pour garder une indépendance géopolitique. **C'est la piste privilégiée à ce jour**, le passage en Suisse étant visé si le projet fédère beaucoup de contributeurs. Freins identifiés côté Suisse : création très réglementée et coûteuse, gestion de trésorerie plus stricte même sans but lucratif, ce qui impose un comptable confirmé et un compte bancaire en Suisse. `NOTICE.md` porte encore le texte provisoire « [Nom de votre Association / Fondation] ».
* **Feuille de route FPGA puis gravure (complète ADR-002) :** idée de Xavier Bertaux (2026-12-05), si le projet fédère assez de contributeurs : (1) pré-commandes d'une carte FPGA, utilisée 1 à 2 ans en conditions réelles pour faire remonter les retours ; (2) une fois cette validation faite, pré-commandes de la version gravée, avec remise pour ceux qui ont testé la carte FPGA. ADR-002 a déjà accepté le principe (SOM v1 FPGA, SOM v2 ASIC, fabrication à la commande, « crédit pionnier ») ; la durée de test et la collecte des retours restent à décider. Point à étudier : une carte vendue au grand public devra utiliser un FPGA bien moins cher que les gros FPGA de prototypage, donc probablement une version réduite du SoC (par exemple 2 à 4 cœurs au lieu de 8). Le FPGA visé, son coût et le nombre de cœurs qu'il peut accueillir ne sont pas encore évalués.
* **Sortie vidéo – orientation DisplayPort (2026-12-05) :** DisplayPort est préféré ; HDMI est écarté à cause de sa licence et de ses redevances. Risque soulevé par Xavier Bertaux : le pool de brevets DisplayPort (géré par Via LA) demanderait environ 0,20 $ par produit, montant faible mais qui pourrait augmenter. Atténuations envisagées : expiration progressive des brevets des premières versions de DisplayPort (norme de 2006, à vérifier brevet par brevet) et bloc de sortie vidéo conçu pour être remplaçable. Montant et conditions du pool à vérifier à la source.
* **Sortie audio (2026-12-05, orientation) :** le DSP alimente un DAC 8 canaux sans firmware (candidat : TI PCM1690, configuré par registres), de la stéréo 2.0 au 5.1. Le S/PDIF serait limité à la stéréo, car le multicanal sur S/PDIF passe par des formats compressés Dolby / DTS soumis à licence.
* **Bus d'extension maison (2026-12-05, réflexion) :** Xavier Bertaux envisage un bus d'extension propre au projet. Risque qu'il soulève : des fabricants y brancheraient des cartes fermées. Parades envisagées : exiger que les cartes soient publiées sous CERN-OHL-S avec un firmware libre publié ; réserver le logo du projet aux cartes conformes (marque gratuite par auto-déclaration, révocable) ; confiner toute carte derrière l'IOMMU. Recommandation : trancher après la carte FPGA. D'ici là, ADR-014 (pas de slots PCI/PCIe d'extension) reste valable.

## Comment proposer une décision

1. Copier le modèle [`000-template.md`](000-template.md) (ou [`000-template-en.md`](000-template-en.md)) sous le numéro libre suivant, avec un titre court : `NNN-titre-court.md`. Une version dans l'autre langue est bienvenue.
2. Remplir toutes les rubriques, avec le statut **Proposé**. Indiquer les alternatives écartées et signaler clairement les points incertains (timings, brochages, cas limites de l'ISA, licences).
3. Ouvrir une *pull request* qui ajoute la fiche et la ligne d'index correspondante. La discussion a lieu dans la pull request.
4. Quand la décision est prise, mettre à jour **Statut**, **Décidé par** (nom + identifiant GitHub) et **Discussion** (lien vers la pull request), puis fusionner.

### Règles

* **On ne supprime jamais une fiche.** Pour changer d'avis, on écrit une nouvelle fiche qui « Remplace ADR-NNN », et l'ancienne passe au statut « Remplacé par ADR-MMM ».
* Une fiche acceptée ne se modifie que pour corriger une coquille, ajouter un lien ou changer son statut.
* Toute fiche doit respecter `CONTRIBUTING.md` (zéro blob propriétaire, outils ouverts) et rester cohérente avec `docs/memory-map.md`.
* **Qui accepte une décision :** pour l'instant le fondateur du projet. Le comité d'architecture (TAC) cité dans `CONTRIBUTING.md` et ses règles de vote seront fixés par une future fiche.

---

## English summary

**Mission:** European leaders claim digital independence, yet "sovereign" datacenters built on machines designed outside the EU and running on non-European services (AWS, AI engines) are not truly independent. EuroOpenPower aims to provide a fully open, auditable hardware base designed in Europe for real digital sovereignty; every decision here should serve that goal. Contributions from outside the EU are welcome but must never alter the original specification (no backdoors, in firmware or anywhere else). Major vendors (NVIDIA and others) are turning almost exclusively to AI, which is more profitable, abandoning the consumer graphics market at the expense of the users who built their success; the project is not against AI as such, but aims to give users hardware designed for them. In the long run, an open GPU guarantees GPUs will still exist even if vendors leave that market; any manufacturer may build cards on it, provided it respects a licence forbidding any added closed code. Open topics also include the funding roadmap (complements ADR-002): FPGA board pre-orders, 1–2 years of real-world testing and feedback, then ASIC pre-orders with a discount for FPGA testers; a consumer FPGA board will likely need a cheaper FPGA and a reduced SoC (e.g. 2–4 cores), not yet evaluated. Video output is oriented towards DisplayPort (HDMI rejected over licensing/royalties; risk: the DisplayPort patent pool, about $0.20 per product, could increase; to be verified). Audio is oriented towards the DSP driving a firmware-free 8-channel DAC (e.g. TI PCM1690), 2.0 to 5.1, with S/PDIF limited to stereo (multichannel needs licensed Dolby/DTS). A custom expansion bus is also under consideration (Xavier Bertaux, 2026-12-05): the risk is that manufacturers plug closed cards into it; possible safeguards are requiring cards under CERN-OHL-S with published free firmware, reserving the project logo for compliant cards (free, revocable self-declared mark) and confining any card behind the IOMMU; recommended to decide after the FPGA board, ADR-014 (no PCI/PCIe expansion slots) applies until then. Licensing is decided in ADR-009 (accepted): CERN-OHL-S-2.0 for hardware, GPL v3 for firmware, original Apache 2.0 kept for A2O/A2I/Vortex.

This folder is the project's **Architecture Decision Record**: one file per decision, stating what was decided, why, which alternatives were rejected, **who decided**, and when. See the index above (every ADR has an English version).

**To propose a decision:** copy [`000-template-en.md`](000-template-en.md) to the next free number, fill every section with status **Proposed** (flag any uncertainty explicitly), and open a pull request adding the file and its index line. Once decided, set **Status**, **Decided by** (name + GitHub login) and **Discussion** (PR link), then merge. ADRs are never deleted: a new ADR supersedes an old one, whose status becomes "Superseded by ADR-MMM". Open topics include the project's legal structure: a French non-profit association (loi 1901) first, moving to a Swiss association for geopolitical independence if the project attracts many contributors; this is currently the preferred path (Swiss set-up is costlier and stricter on treasury management, requiring a qualified accountant and a Swiss bank account). Until the Technical Architecture Committee mentioned in `CONTRIBUTING.md` is formally set up by a future ADR, decisions are accepted by the project founder.
