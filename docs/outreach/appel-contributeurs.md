# Appel à contributeurs bénévoles

*English version: [call-for-contributors.md](call-for-contributors.md). Mode d'emploi (où publier, règles de chaque lieu) : [README.md](README.md).*

> **Statut :** brouillon proposé, à relire et publier par Xavier Bertaux. Rien n'a encore été publié. Les textes sont faits pour être copiés-collés ; adapter librement.

Ce fichier contient :

1. [Le texte long (texte de référence)](#1-texte-long-texte-de-référence)
2. [Les bons premiers chantiers](#2-bons-premiers-chantiers)
3. [Les versions par public](#3-versions-par-public) : OpenPOWER, Microwatt/LiteX/FuseSoC, Mesa et dri-devel, Hacker News, Reddit, LinkedIn, LinuxFr.org, listes de diffusion, conception analogique et PDK ouverts
4. [La version très courte](#4-version-très-courte-réseaux-sociaux-signature)

---

## 1. Texte long (texte de référence)

### EuroOpenPower : un ordinateur 100 % ouvert, du transistor au pilote. On cherche des bénévoles.

EuroOpenPower est un projet bénévole et à long terme : concevoir un ordinateur complet dont **tout** est publié et auditable, du processeur aux firmwares en passant par le GPU et la carte mère. Pas de blob binaire, pas de microcontrôleur à ROM fermée, pas d'instruction maison. Le projet est né en France, il est porté par Xavier Bertaux, et il cherche ses premiers contributeurs.

**Soyons clairs dès le départ :** rien n'est encore fabriqué. Aujourd'hui, le dépôt contient un registre de 16 décisions d'architecture (ADR) motivées et datées, des études de faisabilité en français et en anglais (CPU, carte mère, GPU, filières de gravure, déclinaison serveur, licences), et les forks de Microwatt, Vortex et A2O intégrés par FuseSoC. Il n'y a pas encore de RTL maison ni de carte. Nous ne promettons aucun délai. C'est justement le bon moment pour peser sur la conception.

#### Pourquoi ce projet

**1. Une indépendance réelle de l'Europe, du matériel au logiciel.**
Les dirigeants européens parlent de souveraineté numérique, mais des datacenters dits « souverains » sont bâtis sur des machines conçues hors de l'Union européenne, avec des firmwares que personne ne peut auditer, et fonctionnent souvent sur des services non européens. Ce n'est pas de l'indépendance. EuroOpenPower veut fournir une base matérielle entièrement ouverte, conçue en Europe, que chacun peut vérifier. Les contributions venues de hors UE sont les bienvenues, sans réserve, mais la règle est la même pour tous : personne ne modifie le cahier des charges, aucune porte dérobée, tout firmware est publié et auditable.

**2. Le grand public abandonné par les fabricants de cartes graphiques.**
Les principaux fabricants de GPU réorientent leur production et leurs efforts vers l'IA, plus rentable, au détriment des utilisateurs qui ont fait leur succès pendant des années. Rien ne garantit qu'il restera dans quelques années des fabricants intéressés par le grand public. Un GPU ouvert, lui, reste disponible : tout fabricant pourra produire des cartes sur cette base, à condition de respecter la licence et de ne rien y ajouter de fermé. Le projet n'est pas contre l'IA ; il veut redonner aux utilisateurs un matériel conçu pour eux.

**3. OpenPOWER : une norme commune ouverte, plutôt qu'une mosaïque d'extensions.**
Nous avons choisi l'ISA Power (OpenPOWER, `ppc64le`) pour le processeur principal, et non RISC-V. RISC-V a ouvert la voie, et nous l'utilisons d'ailleurs (le GPU Vortex et le cœur d'E/S sont RISC-V). Mais côté processeur principal, l'écosystème RISC-V dérive vers des extensions propres à chaque fabricant, parfois fermées ou payantes, qui recréent des silos logiciels incompatibles. OpenPOWER impose une norme commune, libre de droits, gouvernée par l'OpenPOWER Foundation : un logiciel écrit pour la norme tourne sur toute implémentation conforme. Nous nous interdisons toute instruction maison (ADR-004). Enfin, l'ISA Power vient du monde serveur : Linux `ppc64le`, GCC, LLVM, skiboot et petitboot existent déjà et sont matures. Cela permet **une seule plateforme, du poste de travail au datacenter**.

#### La philosophie

* **Des coprocesseurs spécialisés,** dans l'esprit des machines qui ont marqué l'informatique (SGI, Amiga, Atari Falcon et son DSP56001, Archimedes), mais en matériel moderne. Ce n'est pas un projet de rétro-gaming : c'est l'architecture qui nous intéresse, pas la nostalgie.
* **L'ouverture totale avant la performance** (ADR-008). Quand il faut choisir, on choisit l'ouvert.
* **Aucun firmware fermé sur la carte** (ADR-011). Seuls des composants sans firmware (PHY, DAC configurés par registres) sont tolérés.
* **Une plateforme fixe, sans slots PCI/PCIe d'extension** (ADR-014) : une seule configuration matérielle à supporter, seuls les SSD M.2 restent.

#### L'architecture visée

* **CPU** : OpenPOWER, Power ISA 3.1, objectif 8 cœurs avec caches L2/L3 cohérents. Première puce sur la base de **Microwatt** (ADR-012), un cœur dans le désordre conçu en parallèle pour viser à terme 3 GHz sur un nœud avancé.
* **GPU** : puce séparée basée sur **Vortex** (RISC-V, Apache 2.0) avec sa propre VRAM, accessible par le CPU ; API ouvertes Vulkan et OpenCL, OpenGL de bureau (ADR-016). Objectif à long terme : le niveau d'une carte grand public actuelle.
* **DSP audio** : puce séparée dans l'esprit du DSP56001, avec sa propre mémoire, reliée à la sortie son (2.0 à 5.1) et au GPU.
* **Carte mère** : Ethernet RJ45 (MAC ouvert, PHY sans firmware), NVMe, USB rapide, DisplayPort ; Wi-Fi et Bluetooth à firmware libre à l'étude.
* **Chemin** : FPGA d'abord pour valider, puis puce gravée (ASIC). Les études envisagent l'IHP 130 nm open source pour une première puce de test, puis GF 22FDX à Dresde, puis un nœud avancé avec repli européen.

#### Comment le projet fonctionne

* **Bénévole et sans contrainte de temps.** On avance quand c'est prêt.
* **Tout est tracé.** Chaque décision a sa fiche ADR : ce qui a été décidé, pourquoi, les options écartées, qui a décidé et quand. Tout document existe en français et en anglais.
* **Licences** : CERN-OHL-S-2.0 pour le matériel, GPL-3.0-or-later pour les firmwares, GPL-2.0 pour les pilotes du noyau et MIT pour Mesa (ADR-009). Les commits sont signés (DCO).
* **Financement envisagé par pré-commandes**, sans investisseur : d'abord une carte FPGA, utilisée un à deux ans en conditions réelles pour faire remonter les retours, puis la version gravée, avec une remise pour ceux qui auront testé la carte FPGA.
* **Gouvernance envisagée** : une association loi 1901 à but non lucratif, puis une association en Suisse si le projet grandit, pour garder une indépendance géopolitique. Rien n'est encore créé.

#### Qui nous cherchons

* **Électronique analogique et mixte, conception de PHY** *(le profil le plus rare, et le plus attendu)* : PHY mémoire LPDDR4/LPDDR4X et DDR, SerDes (PCIe Gen3 pour le SSD NVMe), PLL/DLL, calibration d'impédance, E/S, sur PDK ouvert (IHP SG13G2) puis GF 22FDX. Aujourd'hui, aucun PHY mémoire ni SerDes ouvert et gravable n'existe : c'est le point dur de la puce gravée ([étude PHY](https://github.com/EuroOpenPower/euroopenpower/blob/main/docs/studies/phy-ouverts.md)). La phase FPGA n'en a pas besoin, ce qui laisse le temps de réunir ce groupe. Même un avis ponctuel sur la faisabilité nous aide.
* **RTL / VHDL** : Microwatt (multi-cœur, caches cohérents, montée vers l'ISA 3.1), cœur dans le désordre, unités vectorielles VMX/VSX, IOMMU, contrôleurs (USB, Ethernet).
* **Conception physique ASIC** : synthèse, placement-routage, flots ouverts (LibreLane, OpenROAD, Yosys) et commerciaux.
* **FPGA** : portage multi-cœur sur Lattice ECP5 (chaîne ouverte) et grands FPGA, SerDes, PCIe.
* **Carte / PCB** : KiCad, carte FPGA porteuse, chaîne audio, alimentation, intégrité de signal.
* **Firmware** : skiboot et petitboot, firmware libre du cœur d'E/S RISC-V.
* **Noyau Linux** : pilotes DRM/KMS, IOMMU (TCE), son (ALSA).
* **Mesa / Vulkan / OpenGL** : pile Vortex (vortexpipe), conformité CTS, Zink, compilateurs NIR/LLVM.
* **DSP** : architecture d'un DSP audio ouvert, traitement du signal temps réel.
* **Vérification** : cocotb, Verilator, GHDL, intégration continue.
* **Documentation et traduction** FR ↔ EN (et d'autres langues).
* **Juridique** : statuts associatifs, licences, brevets, marques.

Pas besoin d'être expert de tout. Une après-midi par mois compte. Le rythme du projet dépendra surtout du nombre d'ingénieurs qui le rejoindront, en RTL comme en analogique.

#### Par où commencer

1. Lire le [README](https://github.com/EuroOpenPower/euroopenpower) et le [registre des décisions](https://github.com/EuroOpenPower/euroopenpower/tree/main/docs/decisions).
2. Choisir un chantier parmi les [issues « good first issue »](https://github.com/EuroOpenPower/euroopenpower/issues?q=is%3Aissue+is%3Aopen+label%3A%22good+first+issue%22) et le signaler en commentant l'issue, ou proposer le vôtre avec le modèle « Proposer un chantier ».
3. Ouvrir une *pull request* quand le travail est prêt. Pour changer une décision, proposer une fiche ADR.

Dépôt : **https://github.com/EuroOpenPower/euroopenpower**

---

## 2. Bons premiers chantiers

Tirés des études du dépôt. Aucun n'est encore commencé. Chaque chantier a son *issue* GitHub bilingue (objectif, premiers pas, critère de fin) : cliquer sur son numéro, ou voir [toutes les issues « good first issue »](https://github.com/EuroOpenPower/euroopenpower/issues?q=is%3Aissue+is%3Aopen+label%3A%22good+first+issue%22). Chaque chantier tient en quelques semaines de travail bénévole et produit un résultat publiable, même négatif.

| # | Chantier | Compétences | Source |
| :-- | :-- | :-- | :-- |
| [1](https://github.com/EuroOpenPower/euroopenpower/issues/23) | Synthétiser Microwatt sur le PDK ouvert IHP SG13G2 (130 nm) et publier surface et fréquence mesurées. C'est la première action concrète et gratuite recommandée par l'étude des filières. | ASIC, LibreLane / OpenROAD | [Filières de gravure](../studies/filieres-gravure.md) |
| [2](https://github.com/EuroOpenPower/euroopenpower/issues/24) | Faire tourner Microwatt (un cœur, l'étude CPU estime qu'un ECP5 n'en accueille qu'un) sur une carte Lattice ECP5 avec la chaîne ouverte (Yosys, nextpnr) depuis notre fork FuseSoC, démarrer Linux, documenter pas à pas. | FPGA, VHDL | [ADR-012](../decisions/012-microwatt-base-cpu.md), [ADR-013](../decisions/013-microwatt-fork-dependance-fusesoc.md) |
| [3](https://github.com/EuroOpenPower/euroopenpower/issues/25) | Inventaire des écarts entre Microwatt (ISA 3.0) et l'ISA 3.1 : sous-ensemble SFFS d'abord, puis sous-ensemble « Linux » avec VMX/VSX. | Architecture Power | [Faisabilité CPU](../studies/etude-faisabilite-cpu.md) |
| [4](https://github.com/EuroOpenPower/euroopenpower/issues/26) | Mettre en place l'infrastructure de tests cocotb / Verilator dans `sim/` et l'intégration continue GitHub. | Vérification, CI | `sim/` (vide aujourd'hui) |
| [5](https://github.com/EuroOpenPower/euroopenpower/issues/27) | Reproduire la CI de Vortex sous SimX (Vulkan, OpenCL, tests graphiques) et publier les résultats. | Linux, CI | [Support graphique Vortex](../studies/support-graphique-vortex.md), G1 |
| [6](https://github.com/EuroOpenPower/euroopenpower/issues/28) | Obtenir un commit public et reproductible du fork Mesa de Vortex, le forker dans l'organisation et l'épingler. | Git, Mesa | idem, G3 |
| [7](https://github.com/EuroOpenPower/euroopenpower/issues/29) | Passer le CTS Vulkan et le CTS OpenCL sous SimX ; publier la liste des échecs. | Vulkan, OpenCL | idem, G4 |
| [8](https://github.com/EuroOpenPower/euroopenpower/issues/30) | Compiler la pile Vortex (LLVM, Mesa/vortexpipe, PoCL, runtime) pour `powerpc64le-linux-gnu` et lancer SimX sur un hôte ppc64le (QEMU ou machine POWER). | Chaînes de compilation | idem, G2 |
| [9](https://github.com/EuroOpenPower/euroopenpower/issues/31) | Essayer Zink au-dessus de vortexpipe pour l'OpenGL de bureau ; mesurer la version atteinte. | Mesa, OpenGL | idem, G6 |
| [10](https://github.com/EuroOpenPower/euroopenpower/issues/32) | Spécifier le pilote DRM Linux de Vortex et le contrôleur d'affichage (balayage VRAM, DisplayPort, KMS). | Noyau, DRM/KMS | idem, G7-G8 |
| [11](https://github.com/EuroOpenPower/euroopenpower/issues/33) | Pont AXI (Vortex) vers TileLink (VRAM) avec ses tests, conforme à `docs/memory-map.md`. | RTL, vérification | idem, G9 |
| [12](https://github.com/EuroOpenPower/euroopenpower/issues/34) | Spécifier l'IOMMU à tables TCE (modèle POWER, déjà géré par Linux ppc64). | RTL, noyau | [Architecture carte](../studies/architecture-carte.md), ADR-015 |
| [13](https://github.com/EuroOpenPower/euroopenpower/issues/35) | Évaluer le Wi-Fi à firmware libre : AR9271 (open-ath9k-htc-firmware) et AR7010 + AR9280/AR9287 ; mesurer débit et état des pilotes. | Linux, réseau | [Registre, sujets ouverts](../decisions/README.md) |
| [14](https://github.com/EuroOpenPower/euroopenpower/issues/36) | Recenser les contrôleurs hôte USB 2.0 (EHCI) ouverts, ou estimer l'effort pour en écrire un. | RTL, USB | [Architecture carte](../studies/architecture-carte.md) |
| [15](https://github.com/EuroOpenPower/euroopenpower/issues/37) | Schéma KiCad de référence de la chaîne audio (DAC 8 canaux TI PCM1690 en TDM, trois jacks). | PCB, audio | idem |
| [16](https://github.com/EuroOpenPower/euroopenpower/issues/38) | Étude d'intégration du DSP audio sur PULP (ADR-017) : CV32E40P seul, PULPissimo ou grappe PULP ; prise en charge des extensions Xpulp dans GCC/LLVM ; inventaire des licences. *(Remplace l'étude DSP56300 en salle blanche.)* | DSP, RTL, outils | idem |
| [17](https://github.com/EuroOpenPower/euroopenpower/issues/39) | Évaluer la chaîne de démarrage skiboot + petitboot sur Microwatt. | Firmware | [Déclinaison serveur](../studies/declinaison-serveur.md) |
| [18](https://github.com/EuroOpenPower/euroopenpower/issues/40) | Relire et traduire la documentation ; préparer les statuts de l'association ; compléter `NOTICE.md`. | Rédaction, juridique | `NOTICE.md` |
| [19](https://github.com/EuroOpenPower/euroopenpower/issues/50) | Première brique de PHY ouvert sur le PDK IHP SG13G2 : E/S DDR simple, PLL/DLL ou calibration d'impédance, en simulation, en vue d'une navette. Pour analogiciens. | Analogique, mixte, SPICE | [Étude PHY](../studies/phy-ouverts.md) |

---

## 3. Versions par public

Les lieux internationaux sont presque tous anglophones : leurs textes à publier sont dans [call-for-contributors.md](call-for-contributors.md). Les versions françaises ci-dessous en sont la traduction fidèle (pour relecture), plus les textes propres aux lieux francophones (LinkedIn FR, LinuxFr.org).

### 3.1 OpenPOWER Foundation (forum, liste de diffusion, salons de discussion)

**Titre :** EuroOpenPower : un système OpenPOWER entièrement ouvert (Microwatt, GPU Vortex, DSP audio), contributeurs bénévoles recherchés

Bonjour à tous,

Je lance EuroOpenPower, un projet bénévole à long terme pour concevoir un ordinateur entièrement ouvert autour de l'ISA Power : un CPU 8 cœurs Power ISA 3.1 avec caches L2/L3 cohérents, sur la base de Microwatt pour la première puce, un GPU séparé basé sur Vortex avec sa propre VRAM, et un DSP audio dédié. Pas de blob, pas de microcontrôleur à firmware fermé, et aucune instruction maison : nous restons strictement dans l'ISA approuvée, sans utiliser l'espace sandbox (ADR-004).

Pourquoi OpenPOWER : nous voulons une norme commune ouverte et libre de droits, sans extensions fermées propres à chaque fabricant, et l'héritage serveur (skiboot, petitboot, Linux `ppc64le`) qui permet une seule plateforme du poste de travail au datacenter. La motivation de fond est l'indépendance numérique réelle de l'Europe, avec du matériel auditable de bout en bout.

État honnête : rien n'est fabriqué. Nous avons 16 décisions d'architecture documentées, des études de faisabilité (CPU, filières de gravure, déclinaison serveur) et nos forks de Microwatt et A2O épinglés par FuseSoC. Pas de délai promis.

Nous cherchons en particulier des personnes qui connaissent Microwatt, l'ISA 3.1 (compliancy subsets, VMX/VSX), skiboot/petitboot et la conception physique. Bons premiers chantiers : synthèse de Microwatt sur le PDK IHP SG13G2, Microwatt sur ECP5 avec la chaîne ouverte, inventaire des écarts ISA 3.0 → 3.1.

Dépôt : https://github.com/EuroOpenPower/euroopenpower
Toute critique de nos choix est bienvenue, surtout si nous avons mal compris quelque chose sur l'ISA.

Xavier Bertaux

### 3.2 Communautés Microwatt, LiteX et FuseSoC

**Titre :** Microwatt multi-cœur comme base d'une puce 8 cœurs entièrement ouverte : retours et aide bienvenus

Bonjour,

EuroOpenPower a choisi Microwatt comme base du CPU de sa première puce (ADR-012). Notre fork est intégré par FuseSoC, épinglé par commit (ADR-013). Objectif : 8 cœurs, caches L2/L3 cohérents (piste P-Mesh/OpenPiton), d'abord sur FPGA, puis une puce de test sur un PDK ouvert (IHP SG13G2), puis GF 22FDX.

Nous avons des questions pratiques et des chantiers ouverts :
* synthétiser Microwatt sur IHP SG13G2 et publier surface et fréquence ;
* faire tourner Microwatt sur ECP5 avec Yosys/nextpnr (un cœur), puis le multi-cœur sur un grand FPGA, et documenter ;
* infrastructure de tests cocotb/Verilator ;
* réutiliser LiteX/LiteEth/LitePCIe pour l'Ethernet, le DMA et les E/S.

Nous voulons rester proches de l'amont : tout correctif utile retournera vers Microwatt, LiteX ou FuseSoC. Si notre usage de FuseSoC ou nos choix vous semblent maladroits, dites-le.

Rien n'est fabriqué, projet bénévole, pas de délai. Dépôt : https://github.com/EuroOpenPower/euroopenpower

### 3.3 Mesa (mesa-dev) et dri-devel

Texte brut, sans HTML, lignes courtes. Sur dri-devel, préférer d'abord une question technique précise (voir [README](README.md)).

**Objet :** [RFC] Pile graphique ouverte pour un GPU Vortex (RISC-V) sur hôte ppc64le : cherchons conseils et contributeurs

Bonjour,

EuroOpenPower est un projet bénévole qui conçoit un ordinateur entièrement ouvert : CPU OpenPOWER (ppc64le), GPU séparé basé sur Vortex (RISC-V, Apache 2.0) avec VRAM dédiée, aucun firmware fermé. Rien n'est encore fabriqué ; nous travaillons sur simulateur.

Notre étude de la pile Vortex actuelle a trouvé :
- Vulkan via vortexpipe (fork de Mesa), testé sous SimX, sans résultats CTS publiés ;
- OpenCL 1.2 via PoCL ;
- pas d'OpenGL, pas de pilote DRM, pas de contrôleur d'affichage, pile construite sur x86_64 seulement.

Nos objectifs (ADR-016) : Vulkan et OpenCL conformes, OpenGL de bureau via Zink pour commencer, puis un pilote Gallium natif à terme ; un pilote DRM/KMS intégré à l'amont, sous GPL-2.0 côté noyau et MIT côté Mesa.

Nous aimerions l'avis de développeurs Mesa et noyau sur :
1. la bonne façon de structurer un pilote DRM pour un GPU sans firmware dont la mémoire est visible du CPU dans son espace d'adressage ;
2. ce qu'il faudrait pour qu'un tel pilote soit un jour acceptable dans l'amont ;
3. les pièges de Zink sur un pilote Vulkan jeune.

Et bien sûr, toute aide est bienvenue : reproduire la CI, passer le CTS, porter la pile sur ppc64le. Étude détaillée :
https://github.com/EuroOpenPower/euroopenpower/blob/main/docs/studies/vortex-graphics-support.md

Merci,
Xavier Bertaux

### 3.4 Hacker News

**Titre** (lien vers le dépôt, pas « Show HN ») : EuroOpenPower – un ordinateur entièrement ouvert, CPU OpenPOWER, GPU Vortex et DSP audio

**Premier commentaire de l'auteur :** traduction du texte anglais de la section 3.4 de [call-for-contributors.md](call-for-contributors.md).

> Bonjour HN. C'est un projet bénévole à long terme que je lance depuis la France. Le but : un ordinateur dont tout est publiable et auditable, du RTL du CPU au pilote GPU, sans blob et sans microcontrôleur à ROM fermée. Rien n'est fabriqué : le dépôt contient aujourd'hui des décisions d'architecture et des études de faisabilité, plus nos forks de Microwatt et Vortex. Trois raisons : l'Europe parle de souveraineté mais ses datacenters « souverains » tournent sur du matériel et des firmwares qu'elle ne peut pas auditer ; les fabricants de GPU délaissent le grand public au profit de l'IA ; et nous voulions une ISA à norme commune ouverte (Power) plutôt qu'une mosaïque d'extensions. L'étude de faisabilité est franche : 3 GHz n'est pas atteignable avec les PDK ouverts, une première puce sur IHP 130 nm tournerait vers 40 à 100 MHz. Nous cherchons des gens en RTL, conception physique, FPGA, Mesa/DRM et PCB, et surtout des concepteurs analogiques et mixtes : il n'existe aucun PHY mémoire ni SerDes ouvert et gravable, et c'est notre point dur pour la puce gravée. Les critiques sont bienvenues.

### 3.5 Reddit

Lire les règles de chaque sous-forum avant de publier (voir [README](README.md)). Un texte commun, et une phrase d'accroche adaptée à chaque sous-forum.

**Titre commun :** Nous lançons EuroOpenPower, un ordinateur entièrement ouvert (CPU OpenPOWER, GPU Vortex, DSP audio) ; contributeurs bénévoles recherchés

**Accroches :**
* **r/FPGA** : « Notre première étape concrète est Microwatt sur ECP5 avec la chaîne ouverte, puis le GPU Vortex sur FPGA. »
* **r/RISCV** : « RISC-V est au cœur de notre GPU (Vortex) et de notre puce d'E/S (VexRiscv). Pour le CPU principal nous avons choisi OpenPOWER ; voici pourquoi, et nous aimerions votre avis. »
* **r/hardware** : « Un projet bénévole qui veut construire, à long terme, un GPU grand public ouvert, alors que les grands fabricants se tournent vers l'IA. »
* **r/chipdesign** : « Il n'existe aucun PHY mémoire ni SerDes ouvert et gravable. Nous cherchons des concepteurs analogiques et mixtes pour en faire un, à commencer par un PHY LPDDR4X. »
* **r/opensource**, **r/linux_hardware** : « Aucun blob, aucun microcontrôleur à firmware fermé : tout est publié sous CERN-OHL-S et GPL. »

**Corps commun** (traduction du texte anglais à publier, section 3.5 de [call-for-contributors.md](call-for-contributors.md)) :

> EuroOpenPower est un projet open hardware bénévole et à long terme : un ordinateur complet sans aucun firmware fermé.
>
> * **CPU** : OpenPOWER (Power ISA 3.1), objectif 8 cœurs, à partir de Microwatt ; aucune instruction maison.
> * **GPU** : puce séparée basée sur Vortex, avec sa VRAM ; Vulkan, OpenCL, OpenGL de bureau.
> * **DSP audio** : puce dédiée, esprit coprocesseur de l'Amiga et de l'Atari Falcon (l'architecture, pas le rétro-gaming).
> * **Licences** : CERN-OHL-S-2.0 pour le matériel, GPL pour les firmwares.
>
> **Pourquoi** : une vraie indépendance numérique européenne (du matériel auditable, pas des clouds « souverains » sur des machines étrangères) ; des fabricants de GPU qui délaissent le grand public pour l'IA ; une ISA à norme commune ouverte plutôt que des extensions propres à chaque fabricant.
>
> **État, honnêtement** : rien n'est fabriqué. Décisions et études de faisabilité rédigées (FR/EN) ; pas encore de RTL maison. Pas de délai. Financement plus tard par pré-commandes (carte FPGA d'abord).
>
> **Profil le plus recherché** : concepteurs analogiques et mixtes pour des PHY mémoire et SerDes ouverts, qui n'existent pas encore.
>
> **Bons premiers chantiers** : Microwatt sur le PDK ouvert IHP 130 nm ; Microwatt sur ECP5 ; CI cocotb/Verilator ; CI de Vortex et CTS Vulkan sous SimX ; Wi-Fi à firmware libre (AR9271).
>
> https://github.com/EuroOpenPower/euroopenpower

### 3.6 LinkedIn (français)

Je lance un appel à ingénieurs bénévoles pour EuroOpenPower.

L'Europe parle de souveraineté numérique. Mais nos datacenters « souverains » tournent sur des machines conçues ailleurs, avec des firmwares que personne ne peut auditer. Et pendant ce temps, les grands fabricants de cartes graphiques se tournent vers l'IA et délaissent le grand public.

EuroOpenPower veut concevoir un ordinateur entièrement ouvert, du processeur aux pilotes :
🔹 CPU OpenPOWER (Power ISA 3.1), une norme commune ouverte et libre de droits, sans extension fermée
🔹 GPU ouvert basé sur Vortex, avec sa propre mémoire
🔹 DSP audio dédié, dans l'esprit des grandes machines à coprocesseurs (SGI, Amiga, Atari Falcon)
🔹 Aucun firmware fermé, licences CERN-OHL-S et GPL
🔹 Une même plateforme du poste de travail au datacenter

Soyons honnêtes : rien n'est encore fabriqué. Nous avons posé les décisions d'architecture et les études de faisabilité. C'est un projet de long terme, bénévole, financé à terme par des pré-commandes.

Le profil le plus rare : ingénieurs en électronique analogique et mixte (PHY mémoire, SerDes). Aucun PHY de ce type n'existe encore en version ouverte, et c'est la clé de la puce gravée.

Nous cherchons aussi des profils RTL/VHDL, conception ASIC, FPGA, PCB, firmware, noyau Linux, Mesa/Vulkan, DSP, vérification, documentation et juridique. Même quelques heures par mois comptent.

👉 https://github.com/EuroOpenPower/euroopenpower

#OpenHardware #OpenPOWER #SouverainetéNumérique #Semiconducteurs #FPGA #Linux

### 3.7 LinuxFr.org (journal)

**Titre :** EuroOpenPower : appel à bénévoles pour un ordinateur entièrement ouvert, de la puce au pilote

Bonjour nal,

Je voudrais te présenter un projet que je lance et pour lequel je cherche du monde : EuroOpenPower. L'idée est simple à énoncer et longue à réaliser : un ordinateur complet dont tout est libre et auditable, le RTL du processeur, celui du GPU, la carte mère, les firmwares et les pilotes. Pas un seul blob, pas un microcontrôleur à ROM fermée.

Pourquoi ? D'abord parce que la « souveraineté numérique » européenne s'arrête souvent au contrat d'hébergement : les machines, leurs firmwares et une partie des services restent conçus ailleurs. Ensuite parce que les fabricants de cartes graphiques regardent surtout vers l'IA, et que rien ne garantit qu'ils s'intéresseront encore au grand public dans quelques années. Enfin parce que je voulais un processeur sur une norme commune ouverte : ce sera l'ISA Power d'OpenPOWER, libre de droits, sans instruction maison, avec un Linux `ppc64le`, skiboot et petitboot déjà matures.

L'architecture reprend l'esprit des machines à coprocesseurs (SGI, Amiga, Atari Falcon, Archimedes) : CPU Microwatt multi-cœur pour commencer, GPU Vortex sur sa propre puce avec sa VRAM, DSP audio dédié. Pas de slot d'extension : une seule configuration matérielle.

Où en est-on ? Nulle part côté silicium, et je préfère le dire. Il y a un registre de 16 décisions d'architecture, des études (CPU, filières de gravure européennes et taïwanaises, pile graphique Vortex, déclinaison serveur), les forks de Microwatt et Vortex intégrés par FuseSoC. Tout en français et en anglais. Licences CERN-OHL-S pour le matériel, GPL pour les firmwares.

Le chantier le plus difficile, et le moins couru, est analogique : il n'existe aucun PHY mémoire ni SerDes ouvert et gravable. Si tu as déjà dessiné une PLL, une E/S DDR ou un SerDes, ton avis nous intéresse, même ponctuellement.

D'autres chantiers sont prêts à être pris : synthèse de Microwatt sur le PDK ouvert d'IHP, Microwatt sur ECP5, CTS Vulkan sur le simulateur Vortex, Wi-Fi à firmware libre avec l'AR9271, schéma KiCad de la chaîne audio… La liste complète est dans le dépôt.

https://github.com/EuroOpenPower/euroopenpower

Critiques bienvenues, elles font avancer le projet.

### 3.8 Listes de diffusion génériques (texte brut)

**Objet :** [ANN] EuroOpenPower : ordinateur entièrement ouvert, appel à contributeurs bénévoles

Reprendre le texte long (section 1) en texte brut, sans émojis, et terminer par les cinq premiers chantiers et le lien du dépôt.

### 3.9 Conception analogique et PDK ouverts

Pour toucher les ingénieurs analogiques et mixtes, profil le plus rare du projet. Le texte à publier est en anglais, section 3.8 de [call-for-contributors.md](call-for-contributors.md) ; ci-dessous sa traduction. Lieux possibles : communautés des PDK ouverts (IHP SG13G2, SkyWater, GF180), communauté FOSSi, r/chipdesign, et courriel direct aux laboratoires européens cités par l'étude PHY (ETH Zurich, RPTU Kaiserslautern, IHP). **[À vérifier]** les règles de chaque lieu avant de publier.

**Titre :** PHY mémoire et SerDes ouverts pour un ordinateur entièrement ouvert : nous cherchons des concepteurs analogiques et mixtes

Bonjour,

EuroOpenPower est un projet bénévole à long terme : un ordinateur entièrement ouvert, avec un CPU OpenPOWER (base Microwatt), un GPU séparé basé sur Vortex avec sa propre VRAM et un DSP audio, sans aucun firmware fermé (ADR-011). Rien n'est encore fabriqué.

Notre étude des PHY confirme ce que beaucoup d'entre vous savent déjà : il n'existe aucun PHY mémoire (DDR4/LPDDR4 et au-delà) ni SerDes ouvert, gravable et éprouvé en silicium. Les FPGA couvrent notre première phase, mais la puce gravée (première cible GF 22FDX, puces de test sur IHP SG13G2) en aura besoin. Les PHY DDR sous licence dépendent en général d'un firmware d'entraînement fermé, que nos règles excluent.

La piste proposée, non tranchée : un premier PHY LPDDR4/LPDDR4X ouvert, partagé par la RAM du CPU et la VRAM du GPU de première génération, derrière une interface DFI pour rester remplaçable, avec un entraînement fait par notre propre code libre ; puis un SerDes PCIe Gen3 pour le SSD NVMe ; en commençant par des briques simples (E/S DDR, PLL/DLL, calibration d'impédance) sur les navettes IHP. Nous aimerions l'avis de personnes qui ont conçu des PHY DDR/LPDDR, des SerDes, des PLL/DLL ou des E/S :

1. Un PHY LPDDR4X ouvert est-il réaliste pour une équipe bénévole associée à un laboratoire, et à quel nœud ?
2. Que prototyperiez-vous en premier sur un PDK ouvert ?
3. Que sous-estimons-nous ?

Un avis ponctuel nous aide déjà. Étude (FR/EN) : https://github.com/EuroOpenPower/euroopenpower/blob/main/docs/studies/phy-ouverts.md

Xavier Bertaux

---

## 4. Version très courte (réseaux sociaux, signature)

> EuroOpenPower : un ordinateur 100 % ouvert, CPU OpenPOWER, GPU Vortex et DSP audio, sans aucun firmware fermé. Pour une vraie indépendance numérique de l'Europe et un GPU grand public qui ne disparaîtra pas. Rien n'est encore fabriqué : on cherche des bénévoles. https://github.com/EuroOpenPower/euroopenpower
