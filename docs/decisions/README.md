# Registre des décisions d'architecture (ADR)

*English summary below.*

Ce dossier garde une **trace écrite de chaque décision** prise sur le projet EuroOpenPower : ce qui a été décidé, pourquoi, quelles alternatives ont été écartées, **qui a décidé** et quand. Une fiche par décision, en français et en anglais.

## Mission du projet

Selon Stephane, fondateur du projet : les dirigeants européens revendiquent l'indépendance numérique, mais des datacenters dits souverains construits sur des machines conçues hors de l'Union européenne, et fonctionnant sur des services comme AWS ou des moteurs d'IA non européens, ne sont pas réellement indépendants. EuroOpenPower veut offrir une base matérielle entièrement ouverte et auditable, conçue en Europe, pour une vraie souveraineté numérique. Chaque décision de ce registre doit servir cet objectif.

* **Contributions hors Union européenne :** elles sont bienvenues, mais ne doivent jamais modifier le cahier des charges d'origine. En particulier, aucune porte dérobée (*backdoor*) n'est admise, ni dans les firmwares ni ailleurs.
* **Un marché grand public délaissé :** les grands fabricants (NVIDIA et d'autres) s'orientent presque exclusivement vers l'IA, plus rentable, et délaissent le marché des cartes graphiques, au détriment des utilisateurs qui ont fait leur succès pendant des années. Le projet ne s'oppose pas à l'IA en soi ; il vise à redonner aux utilisateurs un matériel conçu pour eux.
* **Garantir l'avenir du GPU :** vu l'orientation actuelle du marché, rien ne garantit qu'il restera dans quelques années des fabricants intéressés par les cartes graphiques. Un GPU ouvert, lui, restera disponible. Tout fabricant pourra produire des cartes sur cette base, à condition de respecter la licence, qui doit interdire tout ajout de code fermé : c'est bénéfique pour les utilisateurs.

## Index

| N° | Décision | Statut | Décidé par | Date | FR | EN |
| :-- | :-- | :-- | :-- | :-- | :-- | :-- |
| 001 | Architecture globale (CPU OpenPOWER A2O, DSP audio, GPU Vortex, mémoire partagée) | Accepté | Fondateur(s) du projet | 2026-12-04 | [FR](001-architecture-globale.md) | [EN](001-global-architecture.md) |
| 002 | Modularité (carte mère + SOM) et modèle économique FPGA → ASIC | Accepté | Fondateur(s) du projet | 2026-12-04 | [FR](002-modularite-et-modele-economique.md) | [EN](002-modularity-and-economic-model.md) |
| 003 | OpenPOWER plutôt que RISC-V | Accepté | Stephane (@bertauxx72) | 2026-12-04 | [FR](003-openpower-plutot-que-riscv.md) | [EN](003-openpower-over-riscv.md) |
| 004 | ISA OpenPOWER approuvée uniquement, aucune instruction maison | Accepté | Stephane (@bertauxx72) | 2026-12-04 | [FR](004-isa-stricte-sans-extension.md) | [EN](004-strict-isa-no-custom-extensions.md) |
| 005 | Cible finale ASIC, FPGA pour la validation | Accepté | Stephane (@bertauxx72) | 2026-12-04 | [FR](005-cible-asic-validation-fpga.md) | [EN](005-asic-target-fpga-validation.md) |
| 006 | GPU et DSP en puces séparées avec mémoire dédiée accessible par le CPU | Accepté | Stephane (@bertauxx72) | 2026-12-04 | [FR](006-gpu-dsp-puces-separees.md) | [EN](006-gpu-dsp-separate-chips.md) |
| 007 | RJ45 : MAC Ethernet ouvert + PHY gigabit sans firmware | Accepté | Stephane (@bertauxx72) | 2026-12-04 | [FR](007-ethernet-mac-ouvert-phy-sans-firmware.md) | [EN](007-ethernet-open-mac-firmware-free-phy.md) |
| 008 | Ouverture totale avant performance, sans contrainte de temps | Accepté | Stephane (@bertauxx72) | 2026-12-04 | [FR](008-ouverture-avant-performance.md) | [EN](008-openness-over-performance.md) |

## Sujets ouverts (pas encore décidés)

Ces sujets sont à l'étude. Ils deviendront des fiches quand une décision sera prise.

* **Wi-Fi à firmware libre :** AR9271 (1x1, 150 Mbit/s) ou AR7010 + AR9280/AR9287 (2x2, 300 Mbit/s) en USB, ou openwifi sur SDR/FPGA.
* **Bluetooth 5.1 / 5.4 :** solution ouverte à trouver.
* **Lien physique CPU ↔ GPU / DSP :** voir ADR-006 (PCIe évoqué, non validé).
* **Plage de registres du MAC Ethernet** dans `docs/memory-map.md` : voir ADR-007.
* **Structure juridique et gouvernance :** piste de Stephane (2026-12-04) : créer une association loi 1901 à but non lucratif en France, puis, si le projet grandit, passer sur un statut équivalent en Suisse pour garder une indépendance géopolitique. **C'est la piste privilégiée à ce jour**, le passage en Suisse étant visé si le projet fédère beaucoup de contributeurs. Freins identifiés côté Suisse : création très réglementée et coûteuse, gestion de trésorerie plus stricte même sans but lucratif, ce qui impose un comptable confirmé et un compte bancaire en Suisse. `NOTICE.md` porte encore le texte provisoire « [Nom de votre Association / Fondation] ».
* **Licences à harmoniser :** le fichier `LICENSE` du dépôt est la GPL v3. `NOTICE.md` et `CONTRIBUTING.md` annoncent CERN-OHL-S-2.0 (fortement réciproque) pour le matériel, mais le texte de cette licence n'est pas présent dans le dépôt, et `README.md` (anglais) parle de CERN-OHL-**P** v2 (permissive) pour les schémas. Il faut choisir et documenter une seule licence matérielle. À vérifier avant de choisir : une licence matérielle réciproque oblige à publier les sources du design dérivé, mais ne couvre pas forcément un firmware ou un logiciel fermé ajouté à côté par un fabricant ; l'objectif « aucun ajout de code fermé » demandera sans doute une combinaison de licences (matériel + firmware GPL v3) et éventuellement la politique de marque de `NOTICE.md`.
* **Cœur CPU de départ :** ADR-001 retient IBM A2O ; l'étude CPU compare aussi Microwatt. Une remise en cause passerait par une nouvelle fiche.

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

**Mission:** European leaders claim digital independence, yet "sovereign" datacenters built on machines designed outside the EU and running on non-European services (AWS, AI engines) are not truly independent. EuroOpenPower aims to provide a fully open, auditable hardware base designed in Europe for real digital sovereignty; every decision here should serve that goal. Contributions from outside the EU are welcome but must never alter the original specification (no backdoors, in firmware or anywhere else). Major vendors (NVIDIA and others) are turning almost exclusively to AI, which is more profitable, abandoning the consumer graphics market at the expense of the users who built their success; the project is not against AI as such, but aims to give users hardware designed for them. In the long run, an open GPU guarantees GPUs will still exist even if vendors leave that market; any manufacturer may build cards on it, provided it respects a licence forbidding any added closed code. Open topics also include harmonising licences: `LICENSE` is GPL v3, `NOTICE.md`/`CONTRIBUTING.md` announce CERN-OHL-S-2.0 for hardware (text not in the repo), and `README.md` mentions CERN-OHL-P v2.

This folder is the project's **Architecture Decision Record**: one file per decision, stating what was decided, why, which alternatives were rejected, **who decided**, and when. See the index above (every ADR has an English version).

**To propose a decision:** copy [`000-template-en.md`](000-template-en.md) to the next free number, fill every section with status **Proposed** (flag any uncertainty explicitly), and open a pull request adding the file and its index line. Once decided, set **Status**, **Decided by** (name + GitHub login) and **Discussion** (PR link), then merge. ADRs are never deleted: a new ADR supersedes an old one, whose status becomes "Superseded by ADR-MMM". Open topics include the project's legal structure: a French non-profit association (loi 1901) first, moving to a Swiss association for geopolitical independence if the project attracts many contributors; this is currently the preferred path (Swiss set-up is costlier and stricter on treasury management, requiring a qualified accountant and a Swiss bank account). Until the Technical Architecture Committee mentioned in `CONTRIBUTING.md` is formally set up by a future ADR, decisions are accepted by the project founder.
