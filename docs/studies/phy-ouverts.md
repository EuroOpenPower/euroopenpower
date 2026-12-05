# Étude : PHY mémoire et SerDes ouverts (DDR, VRAM, PCIe, liens entre puces)

> **Document d'étude, pas une décision.** Ce texte rassemble des faits sourcés, des estimations et des pistes de travail. Les décisions du projet sont dans [`docs/decisions/`](../decisions/README.md) ; en cas de divergence, ce sont les fiches ADR qui font foi.
>
> *Version anglaise : [open-phys.md](open-phys.md).*
>
> **Date de l'étude : 5 décembre 2026.** Les prix de l'industrie ne sont presque jamais publiés : chaque montant est daté, sa source indiquée, et doit être revérifié par un devis avant toute décision.

Légende utilisée dans tout le document :

- **[Vérifié]** : fait lu dans la source citée, à la date indiquée.
- **[Déduit]** : estimation ou raisonnement de l'auteur à partir de sources, sans mesure sur notre propre conception.
- **[À vérifier]** : point plausible mais pas confirmé par une source lue pour cette étude.

Demandée par Xavier Bertaux le 5 décembre 2026, après ce constat : *« on ne connaît pas d'émetteur-récepteur série (SerDes) ouvert et gravable à 25 Gb/s ou plus. Le même problème existe pour la mémoire DDR5 : ça implique que l'on est bloqué sur ce point ? Si oui cela implique la VRAM du GPU. »* Puis : *« si on choisit une puce dans la conception de la carte, aucun moyen de changer par la suite »*, et sur le coût d'un PHY sous licence : *« au pire s'il n'y a pas de firmware… mais je préconise l'open si gérable. »* Xavier a ensuite précisé : *« une carte comme la Radxa Orion O6 avait forcément un PHY, je doute que vu le peu de cartes vendues ils aient acquis ça pour 1 à 2 M$ »*, *« au départ on parle d'une gravure à 22 nm, très loin des 5 ou 7 nm actuels »* et *« on va être coincé avec le GPU tout de même »*.

**Priorité de cette étude :** la **première puce en 22 nm (GF 22FDX, Dresde)** et les **prototypes en 130 nm chez IHP**. Les nœuds plus fins sont traités en perspective.

---

## 1. Résumé

- **Le projet n'est pas bloqué, mais c'est le plus gros trou de l'écosystème ouvert.** L'équipe de l'ETH Zurich (PULP), la plus avancée en puces ouvertes, le dit elle-même en 2026 : les PHY hors puce (DRAM, liens entre puces) sont « actuellement le plus gros obstacle » à l'ouverture, et leur logique ouverte reste « rare ». **[Vérifié]** ([Scheffler, CICC 2026](https://www.pulp-platform.org/docs/cicc2026/Paul_Scheffler_OpenChipletsCICC2026.pdf))
- **Phase FPGA : aucun blocage.** Les FPGA contiennent déjà les E/S DDR et les émetteurs-récepteurs ; LiteDRAM (contrôleur et PHY ouverts pour FPGA, DDR3/DDR4, et LPDDR4 ajouté par Antmicro en 2021) fonctionne. **[Vérifié]** ([AB Open, 31 mars 2021](https://abopen.com/news/antmicro-adds-an-lpddr4-phy-to-enjoy-digitals-litedram-releases-test-board/))
- **Puce gravée : aucun PHY DDR4/DDR5/LPDDR5, GDDR6, HBM, PCIe ou SerDes ≥ 25 Gbit/s ouvert et éprouvé en silicium n'a été trouvé.** **[Vérifié par absence]** dans les sources lues ; une recherche plus poussée reste utile.
- **Tous les PHY ne se valent pas.** Les plus faciles à ouvrir sont les liens **parallèles à horloge transmise** (DDR, LPDDR, liens entre chiplets type BoW) : pas de récupération d'horloge, débits de 2 à 8 Gbit/s par fil. Les plus durs sont les **SerDes à récupération d'horloge** (PCIe, Ethernet 25G+). **[Déduit]**
- **Le poste client n'a pas besoin de 25 Gbit/s.** Il lui faut de la DRAM, de la VRAM, du PCIe pour le SSD NVMe (PCIe Gen3 à 8 GT/s suffit pour une première génération) et de l'USB rapide. Le 25 Gbit/s et plus concerne surtout la déclinaison serveur. **[Déduit]**
- **Un PHY sous licence coûte cher, et beaucoup ont un firmware.** Ordres de grandeur **en 22 nm** : 0,3 à 1 M$ pour un PHY LPDDR4/DDR4, 0,5 à 1,5 M$ pour un SerDes PCIe Gen3 ; bien plus en nœud avancé (jusqu'à 5 à 7 M$ pour un SerDes rapide sous 10 nm, seul chiffre public) **[À vérifier, section 5]**. **Radxa n'a rien payé de tel** : elle achète un SoC tout fait (CIX P1, TSMC 6 nm) dont le fabricant a amorti les PHY sur de gros volumes (section 5.4). **Point important pour la condition de Xavier :** Synopsys indique que **tous** ses PHY DDR sont entraînés par un firmware exécuté dans le PHY **[Vérifié]** ; ce firmware est livré en binaire fermé (exemple des puces NXP i.MX 8M) **[Vérifié pour l'existence des binaires]**. Un tel PHY violerait ADR-011.
- **Le GPU n'est pas coincé, mais sa VRAM limitera la première génération.** La piste « LPDDR sur bus très large » (comme les puces Apple M Max et Ultra : 546 et 800 Go/s sans GDDR) **[Vérifié]** évite la GDDR6 et partage le même PHY que la RAM du CPU. Un grand cache L2 dans le GPU réduit aussi le besoin de bande passante : NVIDIA mesure environ 50 % de trafic VRAM en moins grâce au gros L2 de ses cartes RTX 40 **[Vérifié]** (section 6).
- **Recommandation (non tranchée) :** viser comme **premier PHY ouvert un PHY LPDDR4/LPDDR4X**, partagé par la RAM du CPU et la VRAM du GPU de première génération, en partenariat avec un laboratoire européen ; rendre le PHY **remplaçable** grâce à l'interface DFI et à un chiplet d'E/S séparé ; n'accepter un PHY sous licence qu'en dernier recours, **sans firmware** et avec un entraînement fait par notre propre code ouvert.

---

## 2. Ce qu'est un PHY, et pourquoi il bloque

Un contrôleur (mémoire, PCIe, Ethernet) est de la **logique numérique** : il s'écrit en Verilog/VHDL, se simule et se publie comme le reste du RTL. Le **PHY** est la couche physique : émetteurs, récepteurs, boucles à verrouillage de phase (PLL/DLL), lignes à retard, calibration d'impédance, égaliseurs. C'est un circuit **analogique ou mixte**, dessiné à la main pour un procédé de gravure donné. **[Déduit]**

Trois raisons expliquent qu'il n'existe presque pas de PHY ouverts :

1. **Lié au procédé.** Un PHY dessiné pour GF 22FDX ne se porte pas sur TSMC 16 nm sans être redessiné. Or les procédés avancés ont des PDK sous accord de confidentialité : le dessin ne peut pas être publié. Seuls des procédés anciens ont un PDK ouvert : SkyWater 130 nm, GF 180 nm, IHP 130 nm, et récemment ICSprout 55 nm. **[Vérifié]** ([Scheffler, CICC 2026](https://www.pulp-platform.org/docs/cicc2026/Paul_Scheffler_OpenChipletsCICC2026.pdf))
2. **Compétence rare.** La conception analogique rapide demande une équipe expérimentée et plusieurs tours de fabrication. **[Déduit]**
3. **Modèle économique.** Les PHY sont le cœur de métier de Synopsys, Cadence, Rambus et des fondeurs. **[Déduit]**

---

## 3. État des PHY ouverts, par type d'interface

### 3.1 Mémoire DRAM (DDR, LPDDR)

| Travail | Ce que c'est | Ouvert ? | Statut |
| :-- | :-- | :-- | :-- |
| **LiteDRAM** (Enjoy Digital) + PHY LPDDR4 d'Antmicro | Contrôleur et PHY DDR3/DDR4/LPDDR4 **pour FPGA** (utilise les E/S du FPGA) | Oui | Utilisé sur FPGA. Ce n'est pas un PHY gravable : le « PHY » réutilise les blocs analogiques du FPGA. **[Vérifié]** ([AB Open, 2021](https://abopen.com/news/antmicro-adds-an-lpddr4-phy-to-enjoy-digitals-litedram-releases-test-board/)) |
| **Antmicro / Google, Rowhammer Tester** | Plateforme ouverte de test DRAM sur FPGA, DDR4 et DDR5 RDIMM | Oui | FPGA seulement. **[Vérifié]** ([Google Open Source, février 2023](https://opensource.googleblog.com/2023/02/supporting-ddr4-and-ddr5-rdimms-in-open-source-dram-security-testing-framework.html)) |
| **Antmicro, contrôleur et PHY « Tristan » LPDDR4** | Contrôleur LPDDR4 avec interface DFI, PHY pour FPGA Xilinx 7 | Licence non lue | FPGA. **[Vérifié pour l'interface DFI]**, licence **[À vérifier]** ([DeepWiki](https://deepwiki.com/antmicro/lpddr4-dram-controller-integration-soc)) |
| **Berkeley, générateur de contrôleur LPDDR4X** | Générateur ouvert de contrôleur (logique) | Oui (contrôleur) | Rapport technique 2023 ; le PHY n'est pas couvert. **[Vérifié pour le titre]**, détail **[À vérifier]** ([EECS-2023-142](https://www2.eecs.berkeley.edu/Pubs/TechRpts/2023/EECS-2023-142.html)) |
| **luyanaa/ddr-phy** | « PHY SDRAM/DDR/DDR2 pour PDK ouverts » | Oui | Projet individuel ; état et validation **[À vérifier]** (page non lue, limite de lecture du service) |
| **RPTU Kaiserslautern-Landau (Allemagne)** | PHY LPDDR4X x32 en **GF 12 nm**, avec un sous-système RISC-V pour l'entraînement | **Non publié** | Silicium mesuré à 1,6 et 2,133 Gbit/s par broche ; 4,266 Gbit/s seulement en simulation. **[Vérifié]** ([Mestice et al.](https://kluedo.ub.rptu.de/frontdoor/deliver/index/docId/13119/file/A_4.266_Gbps_pin_LPDDR4X_PHY_with_an_Integrated_RISC-V_Subsystem_Optimized_for_Large_Bump_Pitch.pdf) ; [Feldmann et al., arXiv 2503.11654](https://arxiv.org/html/2503.11654v1)) |

**Constat :** pas de PHY DRAM ouvert gravable et éprouvé en silicium. Le travail de Kaiserslautern montre qu'une **équipe universitaire européenne** sait concevoir et mesurer un PHY LPDDR4X en 12 nm. C'est le partenaire naturel d'un futur PHY ouvert, si ses auteurs acceptent de le publier. **[Déduit]**

### 3.2 VRAM du GPU (GDDR6, GDDR7, HBM)

- **Aucun PHY GDDR6/GDDR7 ou HBM ouvert n'a été trouvé.** **[Vérifié par absence]**
- Même la puce ouverte la plus avancée, Occamy (ETH Zurich, GF 12 nm, 2,5D), utilise un contrôleur et un PHY **HBM2E sous licence Rambus**. Les cellules standard Arm, le flot Synopsys et le procédé sont aussi fermés ; seul le RTL logique est ouvert. **[Vérifié]** ([arXiv 2511.15564, novembre 2025](https://arxiv.org/html/2511.15564v1))

Comparaison détaillée des types de VRAM à la section 6.

### 3.3 SerDes (PCIe, Ethernet rapide, USB 3)

| Travail | Débit | Procédé | Statut |
| :-- | :-- | :-- | :-- |
| **OpenSerDes** (Purdue, 2021) | 2 Gbit/s | SkyWater 130 nm (PDK ouvert) | Tout numérique, **simulation après placement seulement**, 438 mW. GDS publié. **[Vérifié]** ([arXiv 2105.13256](https://arxiv.org/abs/2105.13256v1)) |
| **DragonPHY** (Stanford) | Non indiqué sur la page | Non indiqué | Frontal analogique « conçu, gravé et testé », égaliseur numérique gravé. Dépôt [StanfordVLSI/dragonphy2](https://github.com/StanfordVLSI/dragonphy2). **[Vérifié]** ([Stanford VLSI](https://vlsi.stanford.edu/research/open-source-phy)) ; débit, nœud et licence **[À vérifier]** |
| **TU Eindhoven + IHP**, démappeur 8-PAM analogique | 1 Gbit/s | IHP SG13G2 (PDK ouvert) | Brique de récepteur, simulée avec des outils libres. **[Vérifié]** ([arXiv 2603.05127](https://arxiv.org/pdf/2603.05127)) |
| **Berkeley, générateurs de SerDes** (BAG) | Émetteurs très rapides | Procédés avancés | Méthode de génération automatique ; ouverture du résultat **[À vérifier]** ([EECS-2023-213](https://www2.eecs.berkeley.edu/Pubs/TechRpts/2023/EECS-2023-213.html)) |

**Constat :** les SerDes ouverts plafonnent à quelques Gbit/s et sont surtout des démonstrateurs de recherche. Rien d'ouvert n'approche PCIe Gen3 (8 GT/s) éprouvé, encore moins 25 Gbit/s. **[Déduit]**

**Atout européen à noter :** le procédé ouvert **IHP SG13G2 est un BiCMOS SiGe**, dont les transistors bipolaires sont très rapides (procédé utilisé pour la radio et l'optique rapide). Il pourrait servir à des **frontaux analogiques rapides ouverts** (pilotes, récepteurs), même si la logique numérique y reste lente. **[Déduit]** Les fréquences de transition exactes sont **[À vérifier]** dans la documentation du [PDK](https://www.github.com/IHP-GmbH/IHP-Open-PDK).

### 3.4 Liens entre puces et entre chiplets

C'est le domaine **le plus ouvert** :

- **Bunch of Wires (BoW), Open Compute Project.** Spécification 2.0 du 1er mars 2023 : 2, 4, 8, 16, 24 ou 32 Gbit/s par fil ; portable « de 65 nm à 5 nm » ; boîtier organique standard ou interposeur. Licence : contributions sous OWF CLA modifiée, utilisation sous accord OWFa 1.0 modifié (modèle de l'Open Web Foundation, conçu pour des engagements de licence sans redevance **[À vérifier sur le texte]**). Pas encore d'implémentation de référence ouverte. **[Vérifié]** ([spécification BoW 2.0](https://www.opencompute.org/documents/bow-specification-v2-0d-final-pdf/)). Une preuve de silicium existe en GF 14 nm. **[Vérifié]** ([WikiChip Fuse](https://fuse.wikichip.org/?p=3199))
- **Liens de l'ETH Zurich (PULP).** Occamy relie ses chiplets par un lien **tout numérique** à horloge transmise (64 Gbit/s sur le segment large) **[Vérifié]** ; les puces suivantes utilisent des PHY LVDS (plus de 1 Tbit/s agrégé). **[Vérifié]** ([Scheffler, CICC 2026](https://www.pulp-platform.org/docs/cicc2026/Paul_Scheffler_OpenChipletsCICC2026.pdf)). Le caractère ouvert des PHY LVDS est **[À vérifier]**.
- **IHP Open ADK** : kit ouvert d'assemblage 2,5D sur interposeur IHP (voir l'[étude des filières de gravure](filieres-gravure.md)). **[Vérifié]**

**Conséquence pour le lien CPU ↔ GPU / DSP** : l'[étude d'architecture](architecture-carte.md) propose déjà un lien maison à couche physique interchangeable (bus parallèle large d'abord, SerDes plus tard). Les sources ci-dessus confirment que la première étape, parallèle et à horloge transmise, est réalisable de façon ouverte. **[Déduit]**

---

## 4. Ce dont le projet a besoin, et ce qui est vraiment bloquant

| Besoin | Interface | Débit par broche | Phase FPGA | Puce gravée v1 | Bloquant ? |
| :-- | :-- | :-- | :-- | :-- | :-- |
| RAM du CPU | DDR4 / LPDDR4 / DDR5 | 3,2 à 6,4 Gbit/s | LiteDRAM | Aucun PHY ouvert | **Oui** |
| VRAM du GPU | GDDR6 ou LPDDR5/5X | 6,4 à 20 Gbit/s | DDR4 sur FPGA | Aucun PHY ouvert | **Oui** |
| Mémoire du DSP | SRAM / SDRAM | Bas | Oui | SRAM interne ou SDRAM lente possible | Non **[Déduit]** |
| SSD NVMe | PCIe Gen3 x4 | 8 GT/s | LitePCIe | Aucun SerDes ouvert | **Oui** |
| USB rapide | USB 3.x | 5 à 10 Gbit/s | Transceivers FPGA | Aucun SerDes ouvert | **Oui** |
| Ethernet RJ45 | RGMII vers PHY externe (ADR-007) | 125 MHz DDR | Oui | Oui, E/S numériques simples | Non |
| CPU ↔ GPU / DSP | Lien maison parallèle | 0,8 à 4 Gbit/s | Oui | Faisable en ouvert (type BoW) | Non **[Déduit]** |
| Serveur : réseau 25-100G | SerDes 25-112G | 25 à 112 Gbit/s | Corundum | Aucun | Oui, mais hors poste client |

**Conclusion [Déduit] :** pour la première puce gravée du poste client, il faut **trois familles de PHY** : un PHY DRAM (si possible le même pour la RAM et la VRAM), un SerDes de 8 à 10 Gbit/s (PCIe Gen3 et USB 3) et des E/S parallèles simples. Le 25 Gbit/s n'est pas sur le chemin critique du poste client.

---

## 5. Option PHY sous licence : coût, conditions, compatibilité

### 5.1 Qui vend quoi

- **Synopsys** (DesignWare DDR5/4, LPDDR5X/5/4X, LPDDR6, PCIe, SerDes), **Cadence** (DDR, LPDDR, GDDR6, PCIe, SerDes multiprotocole), **Rambus** (HBM, GDDR6), et des PHY propres aux fondeurs ou à leurs partenaires. **[Vérifié]** pour l'existence des catalogues ([Synopsys DDR5/4 PHY](https://www.synopsys.com/designware-ip/interface-ip/ddr/ddr54-phy.html), [Cadence LPDDR4X/DDR4 TSMC 16/12 nm](https://www.cadence.com/en_US/home/resources/brochures/lpddr-4X-4-3-ddr4-phy-ip-for-tsmc-16nm-12nm-br.html), [Rambus GDDR6, 2018](https://www.rambus.com/blogs/introducing-rambus-gddr6-memory-phy/)).
- **Pour GF 22FDX (Dresde)** : Synopsys a annoncé en 2017 des IP DesignWare pour ce procédé, et Uniquify a rejoint le programme FDXcelerator pour y fournir des IP DDR. **[Vérifié]** pour les annonces ([Synopsys, 20 septembre 2017](https://news.synopsys.com/2017-09-20-Synopsys-and-GLOBALFOUNDRIES-Collaborate-to-Develop-DesignWare-IP-for-22FDX-R-Process?asPDF=1), [Embedded Computing](https://embeddedcomputing.com/technology/storage/uniquify-joins-fdxcelerator-program-to-deliver-ddr-memory-ip-to-globalfoundries-22fdx-r-technology-platform)) ; offre actuelle **[À vérifier]**.

### 5.2 Combien ça coûte (question de Xavier)

Les fournisseurs ne publient pas leurs prix. Les rares chiffres publics :

| Source (date) | Bloc | Montant | Statut |
| :-- | :-- | :-- | :-- |
| ETNews, Corée, décembre 2021, d'après l'industrie et IBS | SerDes rapide, nœud sous 10 nm | **5 à 7 M$** (environ 8 Md KRW) | **[Vérifié]** ([ETNews](https://english.etnews.com/20211222200002)) |
| Même source | IP USB | 1 à 1,3 M$ ; PCIe et SATA « dans une fourchette similaire » | **[Vérifié]** |
| Liste libre-soc, février 2020 | PHY DDR3 (Symbiotic EDA) | « 300 k$ ? » (avec point d'interrogation) ; contrôleur « environ 500 k$ » sans précision | **[Vérifié]** pour la citation, montants non confirmés ([libre-riscv-dev](https://lists.libre-soc.org/pipermail/libre-riscv-dev/2020-February/004459.html)) |

Fourchettes de travail, à faire confirmer par devis **[À vérifier]** :

| Bloc | Nœud mûr (22 à 28 nm) | Nœud avancé (16 à 7 nm) | Remarques |
| :-- | :-- | :-- | :-- |
| PHY DDR4 / LPDDR4 | 0,3 à 1 M$ | 1 à 2 M$ | Contrôleur souvent vendu à part ; nous l'écririons nous-mêmes |
| PHY DDR5 / LPDDR5(X) | Rare en nœud mûr | 1,5 à 3 M$ | |
| PHY GDDR6 | Peu disponible | 2 à 5 M$ | Peu de fournisseurs (Cadence, Rambus) |
| PHY HBM | Hors sujet (interposeur nécessaire) | 3 à 7 M$ | Plus coût de l'interposeur et de l'assemblage 2,5D |
| SerDes PCIe Gen3/Gen4 | 0,5 à 1,5 M$ | 1 à 3 M$ | Cohérent avec l'ordre de grandeur USB/PCIe d'ETNews |
| SerDes 25 à 112 Gbit/s | Non disponible | 3 à 7 M$ | Cohérent avec ETNews (5 à 7 M$ sous 10 nm) |

Ces fourchettes recoupent celles déjà données à Xavier dans la discussion, sauf pour le **SerDes rapide**, où la seule source publique donne **plus** (5 à 7 M$ en nœud avancé, contre 1 à 3 M$ annoncé). **[Déduit]**

**À ajouter au prix de licence [À vérifier] :**

- **Redevances par puce** : certaines licences en prévoient (modèle courant chez Rambus et chez certains fournisseurs de SerDes), d'autres non ;
- **Portage** si le PHY n'existe pas encore sur notre procédé (frais d'ingénierie non récurrents, souvent du même ordre que la licence) ;
- **Une licence par procédé** : graver la même puce chez TSMC à Taïwan et chez ESMC à Dresde (même procédé) pourrait se faire sous une seule licence, mais un repli sur GF 22FDX demande un autre PHY ;
- **Assistance à l'intégration et à la qualification.**

Pour comparer : la conception d'une puce complète coûtait environ 51 M$ en 28 nm selon IBS (même article). **[Vérifié]** Les PHY sous licence sont donc une part réelle mais minoritaire du budget d'une première puce. **[Déduit]**

### 5.3 La condition « sans firmware » de Xavier

C'est le point le plus important de cette section :

- **Synopsys entraîne tous ses PHY DDR par un firmware exécuté dans le PHY** : « Synopsys uses this method of training in all of our DesignWare DDR PHY IP ». **[Vérifié]** ([Synopsys, 20 juillet 2020](https://www.synopsys.com/articles/firmware-based-training-ddr-ip.html))
- Ce firmware est distribué **en binaire** : par exemple, les puces NXP i.MX 8M chargent des fichiers `lpddr4_pmu_train_1d_imem.bin` et voisins, rangés sous `firmware/ddr/synopsys` dans le paquet `firmware-imx` de NXP. **[Vérifié]** pour les fichiers ([u-boot, octobre 2021](https://lists.denx.de/pipermail/u-boot/2021-October/464113.html)) ; leur licence exacte (contrat NXP) **[À vérifier]**.
- **Conséquence :** un PHY Synopsys DDR, tel qu'il est vendu, **contredit ADR-011** (aucun firmware fermé) et la condition de Xavier. **[Déduit]**
- **Il existe d'autres modes.** Rambus décrit pour son PHY GDDR6 un mode où **le contrôleur mémoire**, et non le PHY, pilote l'entraînement (« PHY independent mode »). **[Vérifié]** ([Rambus, 2018](https://www.rambus.com/blogs/introducing-rambus-gddr6-memory-phy/)) Avec ce type de PHY, l'entraînement peut être fait par **notre contrôleur ouvert** ou par **notre firmware libre** sur le cœur VexRiscv d'E/S déjà prévu. **[Déduit]**

**Critères proposés pour un PHY sous licence acceptable [Déduit, à décider] :**

1. aucun processeur ni microcode dans le PHY, ou un microcode **dont nous écrivons et publions nous-mêmes** le code ;
2. entraînement et calibration pilotés par notre contrôleur ou notre firmware libre, à partir de registres documentés ;
3. documentation des registres publiable (pour que le firmware libre soit lisible) ;
4. interface standard vers le contrôleur (DFI pour la mémoire, PIPE pour PCIe/USB), pour pouvoir remplacer le PHY ;
5. pas de clause de licence qui empêche de publier le reste de la puce sous CERN-OHL-S (ADR-009).

Le PHY sous licence reste un **dessin fermé** dans une puce ouverte : on ne peut pas l'auditer transistor par transistor. Le risque est comparable à celui des PHY Ethernet externes déjà tolérés (ADR-007), mais **à l'intérieur** de notre puce. **[Déduit]**

### 5.4 Acheter un SoC ou concevoir sa puce : l'exemple de la Radxa Orion O6

Xavier a raison de douter que Radxa ait payé 1 à 2 M$ de PHY. Elle n'en a pas eu besoin :

- La Radxa Orion O6 (présentée le 18 décembre 2024, de 199 à 449 $) utilise le SoC **CIX P1**, gravé en **TSMC 6 nm**, avec de la LPDDR5 sur 128 bits à 5 500 MT/s et du PCIe Gen4. **[Vérifié]** ([CNX Software, 18 décembre 2024](https://cnx-software.com/2024/12/18/radxa-orion-o6-mini-itx-motherboard-is-powered-by-cix-p1-12-core-armv9-soc-with-a-30-tops-ai-accelerator))
- Radxa **achète la puce toute faite** à CIX. C'est **CIX** qui a payé les licences des PHY (LPDDR5, PCIe, USB…) et des cœurs Arm, et qui les amortit sur toutes les cartes et tous les clients du P1 (Radxa, Orange Pi et d'autres). **[Déduit]** Le fournisseur exact des PHY du P1 n'est pas public. **[À vérifier]**
- Le prix est caché dans celui de la puce, et le contrôle aussi : CIX a publié puis fait retirer son manuel de référence, qui ne consacrait que quelques pages à la DDR ; des lecteurs signalent des blobs binaires pour la configuration du démarrage. **[Vérifié pour le retrait du manuel]**, **[Non vérifié pour les blobs]** ([CNX Software, 13 décembre 2025](https://www.cnx-software.com/2025/12/13/cix-releases-p1-cpu-trm-and-de))

**Ce que cela signifie pour EuroOpenPower [Déduit] :**

| Modèle | Qui paie les PHY | Ce que l'on contrôle | Compatible avec le projet ? |
| :-- | :-- | :-- | :-- |
| Acheter un SoC du commerce (Radxa, Raspberry Pi) | Le fabricant du SoC, amorti sur des millions de puces | Rien dans la puce ; firmware souvent fermé | **Non** : ce n'est ni OpenPOWER, ni ouvert (ADR-003, 011) |
| Concevoir sa puce et licencier les PHY | Le projet, une fois par procédé | Tout sauf le dessin du PHY | Possible en dernier recours (section 5.3) |
| Concevoir sa puce avec des PHY ouverts | Le projet et ses partenaires, une fois, puis partagé | Tout | **Objectif** |

Le projet est donc dans la situation de **CIX**, pas de Radxa : il conçoit la puce. Le coût d'un PHY est un coût **fixe**, indépendant du nombre de cartes ; c'est pourquoi le partage entre projets (section 5.6) compte autant.

### 5.5 PHY fournis par les fondeurs, les navettes et les programmes publics

| Source | Ce qui existe | Pour le projet |
| :-- | :-- | :-- |
| **IHP (130 nm, PDK ouvert)** | PDK et bibliothèques ouverts ; dépôt d'IP ouverts ([IHP-Open-IP](https://ihp-open-ip.readthedocs.io/en/latest/)), qui ne liste pas de PHY DDR ni de SerDes **[Vérifié]** | Rien à acheter, mais rien de prêt : nos PHY seraient les premiers |
| **GF 22FDX** | Écosystème de partenaires (Synopsys depuis 2017, Uniquify pour la DDR, SerDes en macro dure chez Global IP Core annoncé le 17 mars 2025, sans prix ni débit publiés) **[Vérifié]** ([Design & Reuse](https://us.design-reuse.com/news/57559/serdes-globalfoundries-22fdx.html)). Des PHY LPDDR4X « 22 nm » existent chez OPENEDGES, fondeur non précisé **[Vérifié]** ([Design & Reuse](https://design-reuse.com/sip/lpddr4x-4-phy-ip-for-22nm-ip-51880)) | Les PHY y sont **sous licence payante** ; GF ne semble pas fournir de PHY DDR gratuit **[À vérifier]** auprès de GF |
| **Europractice** | Accès aux navettes et aux outils pour les universités et PME ; offre d'IP par fondeur **[À vérifier]** | Passage obligé pour les navettes ; offre de PHY à demander |
| **ESA (Agence spatiale européenne)** | Un PHY DDR2/DDR3 conçu pour l'ESA en **ST 65 nm**, RTL disponible pour les activités ESA, macro dure sous licence via ISD SA ; pas encore validé en navette au moment du document (non daté) **[Vérifié]** ([ESA](https://indico.esa.int/event/345/contributions/5451/attachments/3836/5420/QA_-_Hardened_DDR2_3_PHY_development.pdf)) | Précédent européen : un organisme public a fait concevoir son propre PHY DDR pour ne pas dépendre des fournisseurs |
| **Plateforme de conception de la Chips JU (EuroCDP)** | Lancée par la Commission, annoncée le 5 novembre 2026 : 525 M€, coordonnée par imec, accès à des IP, outils, navettes ; subventions jusqu'à 100 k€ (preuve de concept) et jusqu'à 16 M€ (développement) pour les **start-up et PME européennes** **[Vérifié]** ([eeNews Europe](https://www.eenewseurope.com/en/eu-launches-e525-million-chip-design-platform-to-boost-startups/)) | **Piste majeure.** Une association loi 1901 n'est ni une start-up ni une PME : l'éligibilité est **[À vérifier]** ; une structure partenaire pourrait porter la demande |

### 5.6 Partager le coût entre projets ouverts européens

Un PHY ouvert ne se paie qu'une fois, puis sert à tous. Pistes **[Déduit]** :

- **Projet commun « PHY ouverts pour 22FDX et IHP »** avec d'autres projets qui ont le même besoin : l'ETH Zurich (PULP) pour ses chiplets, la RPTU Kaiserslautern pour la LPDDR4X, l'OpenHW Foundation (RISC-V européen) **[À vérifier]** pour leur intérêt. Chacun apporte des ingénieurs ou des fonds ; le résultat est publié sous CERN-OHL-S.
- **Navettes groupées** : partager les places sur les navettes IHP et Europractice pour tester les briques (PLL, E/S DDR, lien BoW).
- **Financement public** : EuroCDP et appels de la Chips JU, éventuellement via un partenaire universitaire ou une PME porteuse.
- **Licence collective** : si un PHY sous licence reste nécessaire en 22FDX, négocier une licence commune à plusieurs projets ouverts ; c'est inhabituel et **[À vérifier]** auprès des fournisseurs.

---

## 6. La VRAM du GPU : est-on coincé ?

Réponse courte **[Déduit]** : **non pour la première génération, oui pour viser une RTX 30/40 tant qu'aucun PHY rapide n'est ouvert.** Le besoin en bande passante grandit avec la puissance du GPU, et les premières générations gravées en 22 nm en demandent peu.

### 6.1 Bande passante nécessaire par génération

Repris de l'[étude d'architecture](architecture-carte.md) (0,015 à 0,06 octet de VRAM par opération flottante, estimation) et complété **[Déduit]** :

| Génération du GPU | Puissance FP32 | VRAM nécessaire | Solution mémoire possible |
| :-- | :-- | :-- | :-- |
| Carte FPGA | 0,05 à 0,2 TFLOPS | 5 à 15 Go/s | DDR4 du FPGA (LiteDRAM) |
| **G1 : première puce, 22 nm** | 0,5 à 2 TFLOPS **[Déduit]** | 15 à 120 Go/s | **LPDDR4X sur 128 à 256 bits : 68 à 136 Go/s** |
| G2 : 22 nm amélioré ou 12 nm | 2 à 5 TFLOPS | 60 à 200 Go/s | LPDDR5X sur 128 à 256 bits : 170 à 340 Go/s |
| G3 : objectif de Xavier, niveau RTX 30/40 | 13 à 30 TFLOPS | 360 à 500 Go/s | LPDDR5X sur 512 bits (680 Go/s), ou GDDR6 sur 256 bits (512 Go/s) |
| Au-delà | 40 TFLOPS et plus | 600 Go/s à 1 To/s | GDDR7 ou HBM |

Calculs de bande passante : largeur du bus × débit par broche ÷ 8. Débits par broche : LPDDR4X 4,266 Gbit/s, LPDDR5 6,4, LPDDR5X 10,67, LPDDR6 jusqu'à 14,4 ([Synopsys, 10 février 2026](https://www.synopsys.com/blogs/chip-design/lpddr6-vs-lpddr5x-lpddr5-differences.html)) ; GDDR6 16 ([Rambus, 2018](https://www.rambus.com/blogs/introducing-rambus-gddr6-memory-phy/)). **[Vérifié pour les débits]**

### 6.2 La piste « LPDDR sur bus très large », à la manière d'Apple

Apple n'utilise pas de GDDR dans ses puces M : la mémoire unifiée LPDDR est montée sur un bus très large, à côté de la puce.

- **M2 Max : 400 Go/s ; M2 Ultra (deux M2 Max assemblées) : 800 Go/s.** **[Vérifié]** ([Apple, juin 2023](https://www.apple.com/newsroom/2023/06/apple-introduces-m2-ultra/))
- **M4 Max : jusqu'à 546 Go/s.** **[Vérifié]** ([MacRumors, 30 octobre 2024](https://www.macrumors.com/2024/10/30/apple-announces-m4-max-chip/)). Ces chiffres correspondent à un bus de 512 bits en LPDDR5 puis LPDDR5X **[Déduit]**.

**Pourquoi c'est intéressant pour nous [Déduit] :**

1. **Un seul type de PHY** pour la RAM du CPU et la VRAM du GPU : un PHY LPDDR ouvert sert deux fois.
2. **Débit par broche plus faible** que la GDDR6 (4 à 10 Gbit/s au lieu de 16 à 20), donc un PHY plus accessible à un premier travail ouvert.
3. **Monter en largeur plutôt qu'en vitesse** : on ajoute des canaux identiques, ce qui est plus simple que de concevoir un PHY plus rapide.
4. **Capacité** : la LPDDR permet beaucoup de mémoire (128 à 192 Go chez Apple), utile aussi pour le calcul.

**Les limites [Déduit] :**

- Beaucoup de broches : un bus de 512 bits demande un grand boîtier et un routage serré. Apple met la mémoire dans le boîtier même ; une carte ouverte devrait souder les puces LPDDR très près du GPU.
- La surface de PHY grandit avec la largeur du bus, donc la taille de la puce aussi.
- Pour un GPU séparé (ADR-006), le GPU porte seul ce bus large.

### 6.3 Le cache du GPU réduit le besoin

NVIDIA a multiplié par 16 le cache L2 de ses cartes RTX 40 (32 Mo sur la RTX 4060 Ti, bus de 128 bits) et mesure **un peu plus de 50 % de trafic VRAM en moins** en moyenne ; une carte Ada à 288 Go/s se comporte comme une carte Ampere à 554 Go/s dans un test isolé. **[Vérifié]** ([NVIDIA, mai 2023](https://www.nvidia.com/en-us/geforce/news/rtx-40-series-vram-video-memory-explained/)) Un grand cache dans la puce Vortex est de la logique numérique et de la SRAM, donc **entièrement ouvert**. C'est un levier à étudier pour compenser une VRAM plus lente. **[Déduit]** La surface de SRAM en 22 nm limite ce levier. **[À vérifier]**

### 6.4 Quand la GDDR6/7 ou la HBM deviennent indispensables

**[Déduit]** :

- **GDDR6** devient utile vers 10 à 20 TFLOPS si l'on veut garder un bus de 256 bits sur une carte classique. Le bus LPDDR5X de 512 bits peut la remplacer, au prix de plus de broches.
- **GDDR7 ou HBM** deviennent nécessaires au-delà de 600 Go/s à 1 To/s, soit au-delà de l'objectif RTX 30/40. La HBM a un faible débit par broche (plus simple électriquement), mais demande un interposeur 2,5D et un approvisionnement difficile pour un petit acheteur **[À vérifier]**. L'interposeur ouvert d'IHP serait la piste européenne.
- **Conclusion pratique :** l'objectif RTX 30/40 de Xavier peut être atteint **sans GDDR**, avec un PHY LPDDR5X ouvert sur bus large et un grand cache. Le vrai prérequis est donc un **PHY LPDDR ouvert qui monte jusqu'à environ 10 Gbit/s**, sur un nœud plus fin que 22 nm.

### 6.5 Recommandation pour la VRAM

1. **G1 (22 nm)** : PHY LPDDR4X ouvert, **commun** au CPU et au GPU, 128 à 256 bits côté GPU.
2. **G2** : LPDDR5X, même famille de PHY, débit plus élevé.
3. **G3 (objectif RTX 30/40)** : LPDDR5X sur 512 bits, plus un grand cache L2, en 12 nm ou plus fin ; GDDR6 sous licence seulement si le PHY ouvert n'est pas prêt.
4. **Au-delà** : GDDR7 ou HBM, selon l'état des PHY ouverts et de l'assemblage 2,5D européen.

Cela modifie l'hypothèse de l'[étude d'architecture](architecture-carte.md), qui prévoyait de la GDDR6 pour la puce finale : la GDDR6 reste possible, mais n'est plus le chemin principal.

---

## 7. Rendre le PHY remplaçable d'une génération à l'autre

Xavier a raison : pour une puce donnée, le PHY est figé dans le silicium. Le but est que **le changer à la génération suivante ne touche pas au reste**. Trois mesures, à graver tôt dans l'architecture **[Déduit]** :

1. **Interfaces standard entre contrôleur ouvert et PHY.**
   - Mémoire : **DFI** (DDR PHY Interface), l'interface que parlent presque tous les PHY DRAM (Synopsys, Cadence) et que le contrôleur d'Antmicro utilise déjà **[Vérifié]**. La spécification est disponible « après signature d'une licence » **[Vérifié]** ([ConsortiumInfo](https://consortiuminfo.org/list/dfi-ddr-phy-interface/)) ; ses conditions et leur compatibilité avec la publication sous CERN-OHL-S sont **[À vérifier]**.
   - PCIe / USB 3 : interface **PIPE** entre contrôleur et SerDes. **[À vérifier]** : conditions d'accès à la spécification.
   - Liens entre chiplets : **BoW**.
2. **PHY regroupés dans un chiplet d'E/S séparé.** Les cœurs CPU et le GPU restent sur leurs propres puces ; seul le petit chiplet d'E/S change quand on passe d'un PHY sous licence à un PHY ouvert, ou d'un procédé à un autre. C'est cohérent avec la piste chiplets de l'[étude serveur](declinaison-serveur.md) et avec le kit ouvert d'IHP. Coût : un lien entre puces de plus, donc un peu de latence et de consommation.
3. **Logiciel inchangé.** Le contrôleur mémoire ouvert garde les mêmes registres d'une génération à l'autre ; seule la partie « entraînement » du firmware libre dépend du PHY. Le noyau Linux et les pilotes ne voient pas la différence.

---

## 8. Feuille de route proposée vers des PHY ouverts

| Étape | Contenu | Procédé | Pour qui | Partenaires possibles |
| :-- | :-- | :-- | :-- | :-- |
| P0 (dès maintenant) | FPGA : LiteDRAM, LitePCIe, transceivers du FPGA | FPGA | Carte FPGA | Enjoy Digital, Antmicro |
| P1 | Briques ouvertes : E/S DDR simples, PLL/DLL, calibration d'impédance, lien parallèle type BoW | IHP SG13G2 / SG13CMOS (navettes gratuites < 2 mm²) | Démonstrateur 100 % ouvert | IHP, TU Eindhoven |
| P2 | PHY DDR3/DDR4 lent ou LPDDR4 à débit réduit, entièrement ouvert | IHP 130 nm | Démonstrateur 1 à 2 cœurs | IHP, ETH Zurich |
| P3 | PHY LPDDR4X ouvert à pleine vitesse ; dessin publiable selon les règles du PDK | GF 22FDX ou GF 12 nm | Première puce client | RPTU Kaiserslautern, ETH Zurich (PULP), Fraunhofer |
| P4 | SerDes 8 à 16 Gbit/s ouvert (PCIe Gen3/Gen4, USB 3) | 22 nm ou plus fin | Remplacer le SerDes sous licence | Stanford (DragonPHY) pour la méthode ; labos européens |
| P5 | LPDDR5X, puis GDDR / HBM ; SerDes 25G+ pour le serveur | 16 à 7 nm | Générations suivantes, serveur | Consortium, financement public (Chips JU) **[À vérifier]** |

**Faisabilité d'un PHY ouvert en 22 nm [Déduit] :** c'est le nœud le plus favorable de la feuille de route. Les débits visés y sont modestes (LPDDR4X à 3,2 à 4,266 Gbit/s, PCIe Gen3 à 8 GT/s), bien en dessous de ce que permet le procédé. Une équipe européenne a déjà mesuré un PHY LPDDR4X à 2,133 Gbit/s en 12 nm (section 3.1), ce qui montre l'ordre de difficulté. En pratique, la première puce 22 nm pourrait combiner : un PHY LPDDR4X ouvert, éventuellement à débit réduit au premier tour ; un lien ouvert de type BoW vers le GPU et le DSP ; et, pour le PCIe du SSD, soit un SerDes ouvert de 5 à 8 Gbit/s, soit un SerDes sous licence respectant la section 5.3. Le calendrier dépend surtout du recrutement d'ingénieurs analogiques.

**Points durs [Déduit] :**

- **Publier un PHY dessiné sur un PDK fermé.** Pour GF 22FDX ou TSMC, le dessin du PHY est couvert par l'accord de confidentialité du PDK : on pourra publier le schéma, la méthode et les générateurs, mais pas le fichier GDS. Seuls les PHY sur IHP (et autres PDK ouverts) seront ouverts de bout en bout. **[À vérifier]** avec chaque fondeur.
- **Compétences.** C'est un chantier d'électronique analogique, distinct du RTL. Il faut recruter un petit groupe d'ingénieurs analogiques ; l'[appel à contributeurs](../outreach/appel-contributeurs.md) devrait le mentionner.
- **Financement.** Plusieurs tours de fabrication par PHY. Les programmes européens (Chips JU, plateformes de conception) sont une piste **[À vérifier]**.

---

## 9. Proposition d'ADR (non tranchée)

Si Xavier le souhaite, une fiche **ADR-019 « Règle des PHY »** pourrait fixer ce qui suit. **C'est une proposition, pas une décision.**

- **Principe :** tout PHY intégré dans nos puces est **ouvert par défaut**.
- **Exception possible, en dernier recours, si aucun PHY ouvert ne convient :** un PHY sous licence est toléré seulement s'il respecte les cinq critères de la section 5.3 (pas de firmware fermé, entraînement par notre code libre, registres documentés, interface standard, licence compatible avec CERN-OHL-S).
- **Isolation :** les PHY sous licence sont placés dans le chiplet d'E/S, derrière des interfaces standard (DFI, PIPE, BoW), pour être remplacés par des PHY ouverts dès qu'ils existent.
- **Transparence :** chaque PHY sous licence est listé publiquement, avec son fournisseur, sa version, ses conditions et la date prévue de remplacement.
- **Chantier permanent :** le projet maintient un groupe de travail sur les PHY ouverts (feuille de route de la section 8).

Options à trancher par Xavier :

- **A.** Adopter cette règle (ouvert par défaut, exception encadrée).
- **B.** Interdire tout PHY sous licence, quitte à retarder la puce gravée ou à limiter ses débits.
- **C.** Reporter la décision après la carte FPGA, qui n'en a pas besoin.

---

## 10. Points incertains et à vérifier

- Prix réels des PHY (devis Synopsys, Cadence, Rambus, fondeurs), redevances, coût de portage.
- Liste des PHY DDR du commerce **sans** firmware intégré, et documentation de leurs registres.
- Conditions de licence de DFI et de PIPE, et compatibilité avec CERN-OHL-S.
- État réel de `luyanaa/ddr-phy`, du dépôt `dragonphy2` (débit, nœud, licence) et des PHY LVDS de l'ETH Zurich.
- Disposition de l'équipe de Kaiserslautern à publier son PHY LPDDR4X ; règles de publication du PDK GF 12 nm.
- Disponibilité de puces LPDDR4X/LPDDR5X et HBM pour un petit acheteur.
- Performances des transistors SiGe d'IHP SG13G2 pour des frontaux de SerDes.
- Fournisseur des PHY du SoC CIX P1 ; offre de PHY de GF pour 22FDX (gratuite ou non) et d'Europractice.
- Éligibilité d'une association, ou d'un partenaire porteur, à la plateforme EuroCDP ; intérêt de l'ETH Zurich, de la RPTU et de l'OpenHW Foundation pour un projet commun de PHY ouverts.
- Taille réaliste d'un cache L2 de GPU en 22 nm ; puissance réelle d'un GPU Vortex gravé en 22 nm.

## Sources principales (consultées le 5 décembre 2026)

- P. Scheffler, *Open Chiplets*, CICC 2026 : <https://www.pulp-platform.org/docs/cicc2026/Paul_Scheffler_OpenChipletsCICC2026.pdf>
- *Toward Open-Source Chiplets for HPC and AI: Occamy and Beyond*, arXiv 2511.15564 (novembre 2025) : <https://arxiv.org/html/2511.15564v1>
- M. Mestice et al., *A 4.266 Gbps/pin LPDDR4X PHY with an Integrated RISC-V Subsystem*, RPTU : <https://kluedo.ub.rptu.de/frontdoor/deliver/index/docId/13119/file/A_4.266_Gbps_pin_LPDDR4X_PHY_with_an_Integrated_RISC-V_Subsystem_Optimized_for_Large_Bump_Pitch.pdf>
- J. Feldmann et al., *Enhanced LPDDR4X PHY in 12 nm FinFET*, arXiv 2503.11654 : <https://arxiv.org/html/2503.11654v1>
- OpenSerDes, arXiv 2105.13256 (2021) : <https://arxiv.org/abs/2105.13256v1>
- Stanford VLSI, Open Source PHY : <https://vlsi.stanford.edu/research/open-source-phy>
- Spécification BoW 2.0 (OCP, mars 2023) : <https://www.opencompute.org/documents/bow-specification-v2-0d-final-pdf/>
- Synopsys, *Advantages of Firmware-Based Training in High-Speed DDR IP* (juillet 2020) : <https://www.synopsys.com/articles/firmware-based-training-ddr-ip.html>
- ETNews, prix des IP de semi-conducteurs (décembre 2021) : <https://english.etnews.com/20211222200002>
- Rambus, PHY GDDR6 (janvier 2018) : <https://www.rambus.com/blogs/introducing-rambus-gddr6-memory-phy/>
- Synopsys, LPDDR6 vs LPDDR5X (février 2026) : <https://www.synopsys.com/blogs/chip-design/lpddr6-vs-lpddr5x-lpddr5-differences.html>
- CNX Software, Radxa Orion O6 et SoC CIX P1 (décembre 2024) : <https://cnx-software.com/2024/12/18/radxa-orion-o6-mini-itx-motherboard-is-powered-by-cix-p1-12-core-armv9-soc-with-a-30-tops-ai-accelerator>
- ESA, PHY DDR2/DDR3 en ST 65 nm (questions-réponses, non daté) : <https://indico.esa.int/event/345/contributions/5451/attachments/3836/5420/QA_-_Hardened_DDR2_3_PHY_development.pdf>
- eeNews Europe, plateforme de conception EuroCDP (novembre 2026) : <https://www.eenewseurope.com/en/eu-launches-e525-million-chip-design-platform-to-boost-startups/>
- Apple, M2 Ultra (juin 2023) : <https://www.apple.com/newsroom/2023/06/apple-introduces-m2-ultra/> ; MacRumors, M4 Max (octobre 2024) : <https://www.macrumors.com/2024/10/30/apple-announces-m4-max-chip/>
- NVIDIA, VRAM des RTX 40 et rôle du cache L2 (mai 2023) : <https://www.nvidia.com/en-us/geforce/news/rtx-40-series-vram-video-memory-explained/>
