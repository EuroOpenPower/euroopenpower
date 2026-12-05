# Déclinaison serveur pour les datacenters européens (étude exploratoire)

> **Document d'étude, pas une décision.** Étude exploratoire demandée par Xavier Bertaux le 5 décembre 2026 (« pour voir ») : la même architecture pourrait-elle servir aux datacenters européens, et que faudrait-il ? Aucune fiche ADR n'en découle. Les décisions du projet sont dans [`docs/decisions/`](../decisions/README.md) ; en cas de divergence, les fiches ADR font foi.
>
> Rédigé par Claude (assistant IA) pour Xavier Bertaux, le 5 décembre 2026. Les affirmations sont marquées **[Vérifié]** (source citée), **[Déduit]** (raisonnement à partir des documents du projet) ou **[À vérifier]** (connaissance générale ou ordre de grandeur non sourcé). *English version: [server-variant.md](server-variant.md).*

## 1. Résumé et verdict

**Oui, en partie, et c'est cohérent avec la mission.** L'intérêt principal, souligné par Xavier Bertaux, est la **cohérence entre les machines individuelles et les datacenters** : même ISA, même chaîne de démarrage, mêmes firmwares, mêmes pilotes et mêmes règles d'ouverture. Un logiciel audité une fois l'est pour les deux gammes.

- **Ce qui peut être strictement commun** : l'ISA (Power ISA 3.1, sans extension, ADR-004), la chaîne de démarrage (skiboot, petitboot), le modèle IOMMU (ADR-015), le cœur d'E/S ouvert et son firmware, le MAC Ethernet ouvert (ADR-007), la politique de firmware (ADR-011, ADR-015), les licences (ADR-009), le flot de vérification, et la distribution Linux `ppc64le`.
- **Plus de cœurs ne demande pas forcément une gravure plus fine** : c'est surtout plus de surface. La piste des **chiplets** (plusieurs petites puces de cœurs dans un boîtier) permettrait de rester sur une gravure européenne accessible et d'utiliser la même puce de cœurs dans les deux gammes (section 4.2).
- **Ce qui doit diverger** : le nombre et le type de cœurs (le cœur dans le désordre est indispensable), le mode hyperviseur, la mémoire ECC en grande quantité, le réseau 25 à 100 Gbit/s, un contrôleur de gestion à distance (BMC) ouvert, le format rack et les alimentations redondantes. Le GPU graphique, le DSP audio et la sortie DisplayPort disparaissent.
- **Le verrou n'est pas propre au serveur** : c'est le même que pour la carte grand public. Tant que le cœur n'implémente pas le vectoriel VMX/VSX et le niveau d'ISA exigé par les distributions, aucune des deux gammes ne fera tourner une distribution standard sans recompilation. Résoudre ce verrou une fois profite aux deux.
- **Coût global pour l'Europe** : environ **1 à 3,5 Md€ sur 10 à 15 ans** pour le surcoût de l'indépendance (matériel ouvert, logiciel, couche cloud), hors bâtiments et usines, soit moins d'un cinquième du fonds européen InvestAI. L'IA reste dépendante des GPU du commerce pour cette décennie (section 10). **[Déduit]**
- **Le premier débouché réaliste n'est pas le serveur généraliste** mais des **équipements de confiance** du datacenter : BMC ouvert, racine de confiance, serveur de clés, DNS, journalisation, stockage froid. Ils demandent peu de performance et beaucoup d'auditabilité, exactement le point fort du projet. **[Déduit]**

## 2. Pourquoi c'est cohérent avec la mission

**[Déduit]** La mission du projet est une souveraineté numérique européenne réelle, face à des datacenters « souverains » bâtis sur des machines et des services hors UE. Une carte personnelle ouverte ne règle qu'une partie du problème : les données des citoyens et des administrations vivent dans les datacenters.

- **Les fondations viennent du serveur.** L'ISA Power vient du monde serveur d'IBM ; skiboot (firmware OPAL) et petitboot ont été écrits pour les serveurs POWER8 et POWER9 ; le modèle IOMMU par tables TCE est celui des serveurs POWER. **[Vérifié par les documents du projet]**
- **L'exigence d'auditabilité est plus forte côté datacenter.** Un BMC à firmware fermé a un accès complet à la machine, réseau compris. Supprimer cette boîte noire est précisément ce qu'un datacenter souverain devrait demander. **[Déduit]**
- **Un seul socle logiciel pour deux marchés** élargit la communauté de relecture : les correctifs de sécurité du serveur profitent au poste de travail, et inversement. **[Déduit]**

## 3. Principe proposé : une plateforme, deux gammes

**[Déduit]** Le principe est de définir des **contrats communs** (ISA, démarrage, IOMMU, interfaces internes, firmware) et de ne faire diverger que les puces et la carte.

| Élément | Commun aux deux gammes | Divergent | Remarque |
| :-- | :-- | :-- | :-- |
| ISA Power 3.1 stricte (ADR-004) | ✔ | | Même binaire `ppc64le` sur les deux gammes |
| Démarrage skiboot + petitboot | ✔ | | Le serveur ajoute le démarrage réseau et le pilotage par le BMC |
| Démarrage vérifié, clés de signature | ✔ | | Même racine de confiance, mêmes outils de signature |
| IOMMU obligatoire (ADR-015) | ✔ | | Plus critique encore en serveur (machines virtuelles) |
| Puce d'E/S, cœur RISC-V ouvert et firmware libre | ✔ (même RTL) | taille | Le serveur demande plus de liens NVMe et réseau |
| MAC Ethernet ouvert (ADR-007) | ✔ (même famille) | débit | 1 Gbit/s grand public, 25 à 100 Gbit/s serveur |
| Politique de firmware (ADR-011, ADR-015) | ✔ | | Même règle ; exceptions identiques (SSD) |
| Licences (ADR-009) | ✔ | | |
| Flot de vérification (cocotb, Verilator) | ✔ | | |
| Cœur CPU | même ISA | ✔ | Microwatt suffit pour la 1re carte, pas pour un serveur |
| Mode hyperviseur | | ✔ | Facultatif en grand public, obligatoire en serveur |
| Mémoire | | ✔ | Serveur : ECC, plusieurs centaines de Go |
| Carte mémoire (`docs/memory-map.md`) | principe | ✔ | Fast RAM limitée à 16 Go dans la carte actuelle ; un serveur demande une autre carte mémoire |
| GPU Vortex, DSP, DisplayPort, audio | | ✔ | Absents du serveur (un accélérateur de calcul Vortex reste une option) |
| BMC | | ✔ | Indispensable en serveur, facultatif en grand public |
| Format, alimentation, refroidissement | | ✔ | Rack 19 pouces ou OCP, alimentations redondantes |

**Conséquence pratique pour le travail en cours** : chaque interface interne (lien entre puces, IOMMU, carte d'interruptions, protocole de cohérence des caches) devrait être conçue dès maintenant pour **monter en échelle** (plus de cœurs, plus de mémoire, plusieurs puces), même si la carte grand public n'en utilise qu'une partie. C'est le principal coût de la cohérence, et il est faible s'il est pris en compte tôt. **[Déduit]**

## 4. Écarts par bloc

### 4.1 CPU

- **Performance par cœur.** Microwatt est un cœur dans l'ordre, sans vectoriel, de l'ordre de 100 MHz sur FPGA (voir l'[étude CPU](etude-faisabilite-cpu.md)). Un serveur demande le cœur dans le désordre prévu par ADR-012, à plusieurs GHz, sur un nœud avancé. **[Vérifié par l'étude CPU]**
- **Fréquence selon la gravure** (d'après l'[étude sur les filières de gravure](filieres-gravure.md) (PR #21)) : Microwatt atteindrait environ 1 GHz en 22 nm à Dresde (0,6 à 1,2 GHz) ; un cœur dans le désordre 1,2 à 2 GHz en 22FDX, 2 à 3 GHz en 16/12 nm (2 à 2,5 GHz plus réaliste pour une équipe bénévole) et 2,5 à 3,5 GHz en 7 nm. **[Déduit, à partir de mesures vérifiées]**
- **Nombre de cœurs.** Les serveurs actuels ont de 32 à plus de 100 cœurs par puce. Une première génération ouverte pourrait viser **16 à 32 cœurs**, ce qui exige que P-Mesh/OpenPiton tienne cette échelle. **[À vérifier]** OpenPiton a été conçu pour des centaines de cœurs, mais son intégration avec Microwatt n'est pas faite.
- **SMT (plusieurs fils d'exécution par cœur).** Utile en serveur, mais source connue de fuites par canaux auxiliaires. **Proposition** : ne pas l'implémenter en première génération, par prudence de sécurité. **[Déduit]**
- **Mode hyperviseur.** L'ISA Power définit un état hyperviseur (bit MSR[HV], registres HSRR, partitionnement logique LPAR) et le mode radix avec traduction imbriquée. KVM sur POWER (KVM-HV) en a besoin. L'étude CPU indique que la MMU de Microwatt fonctionne **sans hyperviseur** ; aucune annonce récente contraire n'a été trouvée. **[À vérifier]** C'est le principal ajout fonctionnel côté cœur. Il reste dans l'ISA approuvée, donc compatible avec ADR-004.
- **Multi-socket.** À écarter en première génération : la cohérence entre puces est un gros chantier. Un serveur à une seule puce (« 1 socket ») couvre la majorité des usages de virtualisation légère. **[Déduit]**
- **Exécution confidentielle.** IBM a défini pour POWER9/POWER10 une *Protected Execution Facility* (ultraviseur). **[À vérifier]** : son statut exact dans l'ISA 3.1 publiée et la licence du logiciel ultraviseur. Une alternative est le chiffrement mémoire transparent dans le contrôleur mémoire, qui ne touche pas à l'ISA.

### 4.2 Plus de cœurs : surface, gravure et chiplets

*Question de Xavier Bertaux (5 décembre 2026) : plus de cœurs implique-t-il une gravure encore plus fine ?*

- **Pas directement.** Plus de cœurs, c'est d'abord **plus de surface de silicium** (et plus de cache, de liens mémoire et de consommation). Une gravure plus fine permet de loger plus de cœurs sur la même surface et de monter en fréquence, mais elle n'est pas obligatoire pour en avoir plus. **[Déduit]**
- **Ce qui limite en pratique une grande puce unique** : le coût (le prix d'une puce croît plus vite que sa surface), le **rendement** (plus une puce est grande, plus la probabilité qu'un défaut la rende inutilisable augmente), la taille maximale gravable en une fois (le réticule, environ 800 mm² **[À vérifier]**) et la **chaleur** à évacuer. Sur un nœud ancien, chaque cœur est plus grand et consomme plus : 32 cœurs en 22 nm feraient une puce bien plus grande et plus chaude qu'en 5 nm. **[Déduit]**
- **La piste des chiplets.** Plusieurs petites puces identiques (par exemple 4 à 8 cœurs chacune) sont assemblées dans un même boîtier et reliées par un lien très court. C'est l'approche d'AMD (EPYC) et, sous une autre forme, d'IBM. **[À vérifier]** pour les détails de chaque fabricant. Avantages pour le projet : **[Déduit]**
  - de **petites puces** ont un bien meilleur rendement et coûtent moins cher en masques ;
  - elles restent gravables sur un **nœud européen accessible** (GF 22FDX à Dresde, voire IHP 130 nm pour des démonstrateurs) ;
  - la **même puce de cœurs** peut servir aux deux gammes : 1 chiplet pour la carte grand public, 4 à 8 pour le serveur. C'est un levier fort de **cohérence** entre les gammes ;
  - la puce d'E/S peut être un chiplet séparé, réutilisé tel quel.
- **Coûts des chiplets** : le lien entre chiplets ajoute de la latence et de la consommation, et l'assemblage avancé (interposeur, substrat organique fin) a un coût et doit trouver un sous-traitant, si possible européen. **[À vérifier]**
- **Standard d'interconnexion à évaluer** :
  - **UCIe** (Universal Chiplet Interconnect Express) est le standard dominant de l'industrie. Le consortium n'offre pas de mécanisme centralisé de licence, et des brevets essentiels peuvent demander une licence « raisonnable et non discriminatoire ». **[Vérifié, voir l'[étude sur les filières de gravure](filieres-gravure.md) (PR #21)]** Sa compatibilité avec CERN-OHL-S (ADR-009) reste **[À vérifier]**.
  - **Bunch of Wires (BoW)**, de l'Open Compute Project : spécification de couche physique publiée sous licence ouverte en 2022 (version 2.0d), pensée pour des nœuds non avancés et des boîtiers simples. **[Vérifié, voir l'[étude sur les filières de gravure](filieres-gravure.md) (PR #21)]** C'est le standard le plus compatible avec l'ouverture du projet, IHP et 22FDX.
  - **IHP Open ADK** : kit ouvert d'assemblage 2,5D sur interposeur IHP, format « .chiplet » libre de droits, présenté en juillet 2026. **[Vérifié, même étude]** Il permettrait des démonstrateurs chiplets 100 % ouverts et européens. L'assemblage avancé européen peut aussi passer par la ligne pilote APECS du Chips Act (Fraunhofer).
  - Le choix devrait suivre la même règle que l'ISA : un **standard ouvert et commun**, sans variante maison. **[Déduit]**
- **Ordre de grandeur** : une puce de 8 cœurs avec caches L2 et L3 ferait environ 40 à 60 mm² en 22FDX, 30 à 45 mm² en 16/12 nm et 18 à 28 mm² en 7 nm. **[Déduit, [étude sur les filières de gravure](filieres-gravure.md) (PR #21)]**

### 4.3 Mémoire et fiabilité (RAS)

- **ECC obligatoire** (DDR5 RDIMM). Le contrôleur mémoire peut être ouvert (LiteDRAM sert de point de départ sur FPGA). **[À vérifier]** pour l'ASIC.
- **Verrou majeur : le PHY DDR5 (couche physique analogique).** Aucun PHY DDR4/DDR5 ouvert et éprouvé pour ASIC n'est connu à ce jour. C'est un verrou partagé avec la carte grand public. **[À vérifier]**
- **Fonctions RAS à prévoir** : correction et signalement d'erreurs, *scrubbing* mémoire, retrait de pages défectueuses, journal d'erreurs lisible par le BMC. Linux gère déjà ces mécanismes (EDAC). **[Déduit]**
- **Point d'attention** : IBM POWER10 a été critiqué pour du firmware fermé dans sa chaîne mémoire (tampon OMI), ce qui a conduit Raptor Computing à ne pas l'adopter. **[À vérifier]** Le projet doit garder un contrôleur mémoire intégré et sans firmware fermé.

### 4.4 Réseau 25 à 100 Gbit/s

- **Côté logique, l'ouvert existe** : [Corundum](https://github.com/corundum/corundum) est une carte réseau ouverte 10/25/100 Gbit/s sur FPGA, avec MAC et PHY ouverts à 10 et 25 Gbit/s ; le 100 Gbit/s sur FPGA AMD utilise toutefois le bloc CMAC du fabricant. **[Vérifié]** Licence BSD à 2 clauses (voir 4.10).
- **Côté physique, le verrou est le SerDes** (émetteur-récepteur série à 25 Gbit/s et plus). Les PDK ouverts (130 à 180 nm) ne permettent pas ces débits ; il faudra un nœud avancé et un SerDes conçu par le projet ou une IP ouverte qui n'existe pas encore à ce niveau. **[À vérifier]**
- **Cartes réseau du commerce** : elles embarquent presque toutes un firmware fermé, ce qu'interdit ADR-011. Le MAC doit donc rester dans la puce du projet, comme pour le RJ45 grand public (ADR-007). Les modules optiques (SFP28, QSFP28) contiennent souvent un petit microcontrôleur : **point à trancher** au regard d'ADR-011. **[Déduit]**

### 4.5 Contrôleur de gestion à distance (BMC)

- **Base existante** : [LibreBMC](https://github.com/OpenPOWERFoundation/librebmc) (OpenPOWER Foundation) fait tourner OpenBMC sur un cœur **Microwatt** dans un FPGA, sur le module ouvert DC-SCM d'Antmicro (format OCP), et a démarré un serveur IBM AC922. C'est une preuve de concept, pas un produit. **[Vérifié]**
- **Cohérence** : un BMC Microwatt garde la même ISA dans toute la machine. Le choix entre Microwatt (cohérence ISA) et un cœur RISC-V ouvert (comme la puce d'E/S) est **à trancher** plus tard. **[Déduit]**
- **Intérêt immédiat** : le BMC est le meilleur premier produit « datacenter » du projet. Il demande peu de performance, il est réalisable sur FPGA dès maintenant, et il supprime la boîte noire la plus dangereuse d'un serveur. **[Déduit]**

### 4.6 Stockage

- **NVMe** au format U.2 ou E3.S, en façade, remplaçable à chaud. Les SSD gardent un firmware fermé : l'exception d'ADR-011 et le confinement IOMMU d'ADR-015 s'appliquent tels quels. **[Déduit]**
- **Chiffrement** des disques côté hôte (le SSD ne voit que des données chiffrées), déjà proposé pour la carte grand public. **[Déduit]**

### 4.7 Extension (ADR-014)

ADR-014 exclut les emplacements PCIe d'extension. En serveur, l'absence totale d'extension est défendable (machine fixe, entièrement connue), mais elle impose que le réseau et le stockage soient prévus sur la carte. **Question ouverte** : un emplacement OCP NIC 3.0 réservé aux cartes du projet serait-il compatible avec ADR-014 ? Aucune proposition n'est faite ici. **[Déduit]**

### 4.8 Format, alimentation, refroidissement

- **Format** : rack 19 pouces (1U ou 2U) ou Open Rack (OCP). L'écosystème OCP est ouvert et documenté (DC-SCM, OCP NIC 3.0). **[À vérifier]** pour les versions exactes.
- **Alimentations redondantes** (format CRPS ou OCP). Elles contiennent presque toujours un microcontrôleur à firmware fermé (PMBus). **Conflit avec ADR-011 à trancher** : soit exception documentée et isolée (pas d'accès au bus mémoire), soit alimentation ouverte conçue par le projet. **[Déduit]**

### 4.9 Sécurité

- **Démarrage vérifié** : même chaîne pour les deux gammes (skiboot, petitboot, noyau signés). **[Déduit]**
- **Racine de confiance matérielle** : une puce TPM du commerce a un firmware fermé. Une alternative ouverte est [OpenTitan](https://opentitan.org) (Apache 2.0). **[À vérifier]** son état de disponibilité en puce discrète. Une racine de confiance intégrée à la puce d'E/S est une autre piste, commune aux deux gammes.
- **Chiffrement mémoire** : voir 4.1.

### 4.10 Stockage de datacenter et cartes réseau rapides (perspective)

*Questions de Xavier Bertaux (5 décembre 2026) : trois SSD en RAID ne suffiront pas en datacenter ; faut-il prévoir de l'iSCSI ou équivalent sur le bus d'E/S ? Les cartes 25/100 Gbit/s sont-elles fermées ?*

**Le stockage d'un datacenter passe par le réseau, pas par un bus spécial.** Les trois emplacements M.2 de la carte grand public suffisent pour un poste de travail, pas pour un datacenter. Mais la solution n'est pas d'ajouter un bus particulier : les serveurs accèdent au stockage partagé par le réseau Ethernet, avec des protocoles logiciels. **[Déduit]**

| Protocole ou système | Principe | État sous Linux et `ppc64le` |
| :-- | :-- | :-- |
| **iSCSI** | Commandes SCSI transportées sur TCP/IP ; standard historique | Initiateur et cible dans le noyau Linux depuis longtemps **[À vérifier]** pour les versions ; sans matériel particulier |
| **NVMe/TCP** | Commandes NVMe transportées sur TCP/IP ; successeur moderne d'iSCSI, latence plus faible | Dans le noyau Linux depuis la version 5.0 (2019), côté client et côté cible ; spécification NVMe/TCP 1.0 publiée en mai 2021 ([Wikipédia](https://en.wikipedia.org/wiki/NVMe_over_TCP)) **[Vérifié]**. Fonctionne sur n'importe quelle carte Ethernet |
| **NVMe over RDMA (RoCE v2)** | Commandes NVMe avec accès direct à la mémoire distante, sans passer par le processeur | Dans le noyau ; demande une carte réseau capable de RDMA **[À vérifier]** pour l'état sur `ppc64le` |
| **Ceph** | Stockage distribué ouvert (blocs, objets, fichiers) réparti sur de nombreux serveurs | Paquets `ppc64le` publiés par IBM (IBM Storage Ceph 5 à 8) et par le groupe de stockage de CentOS ([IBM](https://public.dhe.ibm.com/ibmdl/export/pub/storage/ceph/8/rhel9/ppc64le/?C=M&O=D)) **[Vérifié]** |

**Conséquences pour la conception [Déduit]** :
- **Puce d'E/S** : aucune modification de principe. iSCSI et NVMe/TCP sont du logiciel. Ce qui compte est le **débit du réseau** (25 à 100 Gbit/s) et, plus tard, des **accélérations** dans le MAC ouvert : calcul des sommes de contrôle, découpage TCP, et éventuellement RDMA (RoCE v2) pour NVMe over RDMA.
- **Deux profils de serveurs** : des serveurs de calcul avec peu de disques locaux, et des **serveurs de stockage** avec 12 à 24 baies NVMe en façade (U.2 ou E1.S/E3.S), remplaçables à chaud, gérés par Ceph. Les SSD restent sous l'exception d'ADR-011 et le confinement IOMMU d'ADR-015.
- **Cohérence avec la carte grand public** : le même pilote NVMe, la même IOMMU et le même MAC ouvert servent aux deux gammes. Un poste de travail peut même accéder au stockage du datacenter par NVMe/TCP sans matériel particulier.

**Les cartes 25/100 Gbit/s du commerce : pilotes ouverts, firmware fermé.**
- Les cartes courantes (NVIDIA/Mellanox ConnectX, Intel E810, Broadcom) ont des pilotes intégrés au noyau Linux (`mlx5`, `ice`, `bnxt_en`), mais leur **firmware interne est fermé** et livré sous forme binaire. **[À vérifier]** modèle par modèle. Elles sont donc contraires à ADR-011, et en serveur ADR-014 exclut de toute façon les emplacements PCIe d'extension.
- **Alternatives ouvertes** :
  - [Corundum](https://github.com/corundum/corundum) (Université de Californie à San Diego) : carte réseau 10/25/100 Gbit/s sur FPGA, **licence BSD à 2 clauses** ([LICENSE](https://github.com/corundum/corundum/blob/master/LICENSE)) **[Vérifié]**. MAC et PHY ouverts à 10 et 25 Gbit/s ; à 100 Gbit/s sur FPGA AMD, il utilise le bloc CMAC du fabricant. **[Vérifié]**
  - [OpenNIC](https://github.com/Xilinx/open-nic-shell) (AMD) : coque de carte réseau 100 Gbit/s sur cartes Alveo, sous **licence Apache 2.0**, mais elle s'appuie sur les blocs QDMA et CMAC propriétaires d'AMD. **[Vérifié]** Moins ouverte que Corundum.
  - La **logique** de Corundum (files de paquets, DMA, ordonnancement) peut être reprise dans la puce d'E/S du projet, à côté du MAC ouvert d'ADR-007. **[Déduit]** Sa licence BSD est compatible avec CERN-OHL-S (ADR-009). **[À vérifier]** juridiquement.
- **Point dur** : le **SerDes** (émetteur-récepteur série) à 25 Gbit/s et plus. Aucun SerDes ouvert gravable à ces débits n'est connu ; sur FPGA, ce sont les émetteurs-récepteurs intégrés du fabricant qui font ce travail. Il faudra le concevoir (nœud de 16/12 nm ou plus fin) ou attendre une IP ouverte. **[À vérifier]** Ce verrou est le même que pour la mémoire DDR5 (section 4.3).
- **Modules optiques** (SFP28, QSFP28) : voir section 4.4. Les câbles cuivre passifs (DAC) n'ont pas de microcontrôleur, seulement une petite mémoire d'identification, et contournent le problème pour des liaisons de quelques mètres. **[À vérifier]**

## 5. Écosystème logiciel serveur `ppc64le`

- **Distributions** : RHEL, SUSE, Ubuntu, Debian, Fedora, AlmaLinux et Rocky Linux publient toutes une version `ppc64le`. **[À vérifier]** pour chaque version récente.
- **Niveau d'ISA exigé** : les distributions exigent au minimum POWER8 ou POWER9, avec VMX/VSX, et RHEL 10 pourrait exiger POWER10. **[À vérifier]** C'est le verrou commun aux deux gammes signalé en section 1. L'étude CPU l'a déjà identifié (sous-ensemble « Linux » de l'ISA 3.1).
- **Virtualisation** : KVM-HV et QEMU sont dans le noyau et dans QEMU officiels ; libvirt et OpenStack gèrent `ppc64le`. **[À vérifier]**
- **Conteneurs** : Docker, Podman et Kubernetes fonctionnent sur `ppc64le`, et beaucoup d'images officielles sont multi-architectures. Certaines images courantes n'existent qu'en x86 et ARM. **[À vérifier]**
- **Avantage de la cohérence** : un développeur qui compile pour son poste de travail EuroOpenPower produit le même binaire que celui du serveur. **[Déduit]**

## 6. Positionnement

| Concurrent | Forces | Faiblesses au regard de la mission |
| :-- | :-- | :-- |
| IBM POWER10 / POWER11 | Très performants, même ISA, logiciel mûr | Américain, très cher, conception fermée, firmware fermé dans certaines parties (POWER10) **[À vérifier]** |
| Raptor (Talos II, Blackbird, POWER9) | Entièrement ouverts côté firmware | POWER9 vieillissant ; puce IBM américaine **[À vérifier]** pour l'offre actuelle |
| Ampere et ARM | Nombreux cœurs, bonne efficacité | Licence ARM, entreprises hors UE ; Ampere rachetée par SoftBank **[À vérifier]** |
| SiPearl Rhea1 (UE) | Européen, calcul intensif (HPC) | Cœurs ARM sous licence ; disponibilité annoncée fin 2026 ([Tom's Hardware](https://www.tomshardware.com/pc-components/cpus/sipearls-long-awaited-rhea-cpu-finally-gets-in-the-lab-opening-the-door-for-europes-first-sovereign-hpc-cpu-availability-of-rhea1-is-scheduled-for-end-of-2026-sipearl-vp-says-following-long-development-process)) **[Vérifié]** |
| x86 (Intel, AMD) | Référence du marché | Américain ; moteurs de gestion à firmware fermé (Intel ME, AMD PSP) |

**[Déduit]** Le projet ne concurrencera pas ces puces en performance avant longtemps. Son créneau est l'**auditabilité de bout en bout** : aucune boîte noire du BMC au noyau, conception publique, gouvernance européenne. C'est un argument pour les administrations, la santé, la défense civile et les opérateurs d'infrastructures critiques, même avec une performance modeste.

## 7. Fabrication en Europe

| Site | Nœud | Usage possible | Statut |
| :-- | :-- | :-- | :-- |
| IHP (Francfort-sur-l'Oder) | 130 nm, PDK ouvert SG13G2 | Puces de test, BMC, racine de confiance | Disponible **[Vérifié par l'étude CPU]** |
| GlobalFoundries Dresde | 22 nm FD-SOI (22FDX) | Puce d'E/S, BMC, petit serveur | Disponible, PDK sous NDA **[À vérifier]** |
| STMicroelectronics Crolles | 28 nm FD-SOI | Idem | **[À vérifier]** accès pour un projet ouvert |
| ESMC Dresde (TSMC, Bosch, Infineon, NXP) | 28/22 nm et 16/12 nm (procédés TSMC) | Puce serveur de première génération ; même conception possible à Taïwan et à Dresde | Production visée fin 2027 **[Vérifié, voir l'[étude sur les filières de gravure](filieres-gravure.md) (PR #21)]** ; accès pour un petit client non documenté **[À vérifier]** |

**[Déduit]** Pour un client extérieur, aucun nœud européen accessible n'est plus fin que 12 nm aujourd'hui. Intel grave son procédé Intel 3 en Irlande, mais pour ses propres produits, et GlobalFoundries prépare un FD-SOI de classe 7 nm à Dresde pour 2028 (voir l'[étude sur les filières de gravure](filieres-gravure.md) (PR #21)). Une puce serveur compétitive (5 nm et moins) devrait être gravée hors UE ; le RTL ouvert et vérifiable limite ce risque, mais ne le supprime pas. Les chiplets (section 4.2) sont le moyen de rester plus longtemps sur des nœuds européens.

## 8. Ce qui est réutilisable de la carte grand public

- **Directement** : le RTL du cœur et de la puce d'E/S, l'IOMMU, le MAC Ethernet, le contrôleur NVMe, skiboot, petitboot, le noyau et ses pilotes, la chaîne de signature, le flot de vérification, la carte FPGA comme plateforme de développement. **[Déduit]**
- **Après adaptation** : le protocole de cohérence (plus de cœurs), le lien entre puces (plus de liens), la carte mémoire (plus d'adresses), le contrôleur mémoire (ajout de l'ECC). **[Déduit]**
- **Non réutilisé** : le GPU graphique, le DSP audio, DisplayPort, l'audio, le Wi-Fi et le Bluetooth. Vortex pourrait renaître plus tard comme accélérateur de calcul (OpenCL, ADR-016). **[Déduit]**

## 9. Ordre de grandeur et étapes proposées

Les montants sont **approximatifs** et à revérifier avant toute décision. **[À vérifier]**

| Étape | Contenu | Ordre de grandeur | Dépend de |
| :-- | :-- | :-- | :-- |
| S0, contrats communs | Rédiger les interfaces internes « extensibles » (cohérence, lien entre puces, IOMMU, interruptions) | Travail bénévole, pas de coût matériel | Travaux actuels |
| S1, BMC ouvert | Reprendre LibreBMC (Microwatt + OpenBMC) sur FPGA, d'abord pour piloter la carte FPGA du projet | Quelques milliers d'euros de cartes FPGA | Rien : faisable maintenant |
| S2, équipement de confiance | Petit serveur 1U sur la carte FPGA ou la 1re puce : clés, DNS, journaux, stockage froid | Celui de la carte FPGA et de la 1re puce | Carte FPGA du projet |
| S3, hyperviseur | Ajouter l'état hyperviseur au cœur (dans l'ISA), faire tourner KVM-HV | Plusieurs années-personnes | Cœur dans le désordre ou Microwatt étendu |
| S4, serveur généraliste | 16 à 32 cœurs dans le désordre (par exemple 4 chiplets de 8 cœurs), VMX/VSX, ECC, 25-100 GbE, nœud 22 à 12 nm | Dizaines à centaines de millions d'euros (masques, IP physiques, équipe) | S0 à S3, financement public ou consortium |

**[Déduit]** Les étapes S0 et S1 coûtent peu, renforcent la carte grand public et donnent au projet une première vitrine « datacenter ». S4 ne se conçoit qu'avec des partenaires (programmes européens comme le Chips Act ou l'EPI, laboratoires, opérateurs de cloud) et une gouvernance solide (association, voir les sujets ouverts).

## 10. Coût global pour l'Europe (ordre de grandeur)

*Question de Xavier Bertaux (5 décembre 2026) : quel coût global, approximatif, pour que l'Europe bâtisse des datacenters totalement indépendants sur cette plateforme ouverte ?*

> **Avertissement.** Tous les montants de cette section sont des **ordres de grandeur** à ±50 % au mieux, datés de décembre 2026. Ceux marqués **[Vérifié]** viennent d'une source citée ; les autres sont **[Déduit]** ou **[À vérifier]**. Les coûts de gravure et les fréquences viennent de l'[étude sur les filières de gravure](filieres-gravure.md) (PR #21).

### 10.1 Ce qu'il faut compter, et ce qu'il ne faut pas compter

**[Déduit]** Les bâtiments, l'électricité et le refroidissement se construisent déjà en Europe (OVHcloud, Mistral, programme européen des « AI Gigafactories »), avec ou sans ce projet. Le **surcoût de l'indépendance** est ailleurs : concevoir une pile matérielle et logicielle ouverte (processeur, carte, BMC, firmware) et l'entretenir génération après génération. C'est ce surcoût qui est chiffré ici.

### 10.2 Programme matériel serveur (conception)

| Poste | Ordre de grandeur | Statut |
| :-- | :-- | :-- |
| Puce de cœurs (chiplet dans le désordre, VMX/VSX, hyperviseur), en 22 à 12 nm | 30 à 100 M€ par génération | **[Déduit]** à partir des repères ci-dessous |
| Blocs physiques ouverts à créer (PHY DDR5, SerDes 25 à 112 Gbit/s, PCIe) | 50 à 150 M€, une fois, puis entretien | **[À vérifier]** : aucun équivalent ouvert n'existe |
| Puce d'E/S, BMC, racine de confiance | 20 à 60 M€ | **[Déduit]** |
| Cartes, châssis, alimentation ouverte, assemblage des chiplets, qualification | 20 à 50 M€ | **[Déduit]** |
| **Total première génération** | **≈ 130 à 350 M€** | **[Déduit]** |
| **Sur 10 à 15 ans (3 générations, équipe permanente)** | **≈ 0,6 à 1,3 Md€** | **[Déduit]** |

**Repères** : le cabinet IBS estime la conception d'une puce en 5 nm à environ 480 M$ (modèle), les coûts réels observés étant plutôt de 50 à 66 % inférieurs ([Silicon Analysts](https://siliconanalysts.com/market-data/nre-design-cost)) **[Vérifié]**. Un nœud de 22 à 12 nm coûte nettement moins, mais aucune source publique fiable n'a été trouvée pour ces nœuds **[À vérifier]**. À titre de comparaison, SiPearl, le concepteur européen de processeurs (cœurs ARM sous licence), a levé 130 M€ en série A en 2025 ([Bloomberg](https://www.bloomberg.com/news/articles/2025-07-08/chipmaker-sipearl-raises-130-million-in-eu-sovereign-ai-push)) **[Vérifié]**, en plus des financements du programme européen EPI. Pour une puce de 28 à 7 nm, le coût complet d'un projet de jeune entreprise (outils, blocs sous licence, vérification, masques) va de 5 à 30 M$ selon Silicon Analysts **[Vérifié, cité par l'[étude sur les filières de gravure](filieres-gravure.md) (PR #21)]** ; un cœur serveur dans le désordre avec VMX/VSX et hyperviseur, conçu sans blocs sous licence, demande nettement plus, surtout en équipe.

### 10.3 Logiciel

- **Bas de la pile** (firmware, noyau, pilotes, distribution `ppc64le`, KVM) : l'essentiel existe déjà pour POWER. Adapter et maintenir : **≈ 20 à 50 M€ sur 10 ans**. **[Déduit]**
- **Couche cloud** (équivalents des services d'AWS : orchestration, stockage objet, bases de données gérées, identité, facturation) : c'est le problème signalé par Xavier, et il est **indépendant du processeur**. Des briques ouvertes existent (OpenStack, Kubernetes, Ceph, etc.). Les combler et les industrialiser coûte **plusieurs centaines de millions à quelques milliards d'euros** **[À vérifier]**. C'est précisément l'objet du projet européen IPCEI-CIS : jusqu'à **1,2 Md€ d'aides publiques et 1,4 Md€ d'investissements privés**, 19 entreprises de 7 États membres, approuvé le 5 décembre 2023 ([Commission européenne](https://competition-policy.ec.europa.eu/state-aid/ipcei/approved-ipceis/cloud_en)) **[Vérifié]**. Le projet n'a pas à refaire ce travail : il lui suffit que ces logiciels tournent sur `ppc64le`.

### 10.4 Déploiement

- **Coût des bâtiments** : environ 16 M$ par mégawatt à Zurich, et Paris, Berlin, Amsterdam ou Dublin figurent parmi les sites les plus chers du monde (indice Turner & Townsend, cité par [Consultancy.eu](https://www.consultancy.eu/news/14527/high-data-centre-construction-costs-put-europe-at-disadvantage-in-global-ai-race), novembre 2026) **[Vérifié]**. Ce coût existe déjà sans le projet.
- **Serveurs** : les serveurs ouverts remplacent des achats qui auraient lieu de toute façon. Le vrai surcoût vient de la **performance par watt** : si la première génération est 2 à 4 fois moins efficace que l'état de l'art **[Déduit]**, il faut plus de serveurs, de place et d'électricité pour le même service. D'où la recommandation de commencer par les équipements de confiance (BMC, clés, plan de contrôle), où la performance compte peu.
- **Fabrication en Europe** : graver ces puces dans une usine européenne existante (GF Dresde, ESMC Dresde) ne demande pas de construire d'usine. Une usine de pointe en 2 nm est estimée à environ **28 Md$** ([TechSpot](https://www.techspot.com/news/101319-2nm-capable-wafer-fab-come-28-billion-tag.html), d'après IBS) **[À vérifier]** : c'est un autre ordre de grandeur, qui relève de la politique industrielle (Chips Act), pas de ce projet.
- **Fabrication des puces elles-mêmes** (d'après l'[étude sur les filières de gravure](filieres-gravure.md) (PR #21), fabrication seule, hors boîtier et test) : une puce 8 cœurs coûte environ **150 $ en 22 nm à Dresde** et **350 $ en 7 nm à Taïwan** pour 10 000 exemplaires, puis environ **18 $ et 38 $** pour 100 000 exemplaires. Un jeu de masques coûte environ 1 à 1,5 M$ en 22 nm. **[Vérifié pour les prix de plaquettes et de masques, Déduit pour le coût par puce]** À l'échelle d'un datacenter, le prix du silicium est donc négligeable ; ce sont la conception et la performance par watt qui comptent. Graver la même conception à Taïwan et chez ESMC (mêmes procédés TSMC) coûte peu de plus ; un repli sur GF 22FDX demande une deuxième conception physique (environ 30 à 50 % du coût de la première).

### 10.5 Bilan

| Bloc | Ordre de grandeur | Remarque |
| :-- | :-- | :-- |
| Matériel ouvert (processeur, carte, BMC), 10 à 15 ans | 0,6 à 1,3 Md€ | Cœur du projet |
| Bas de la pile logicielle | 0,02 à 0,05 Md€ | En grande partie déjà là |
| Couche cloud (équivalents AWS) | 0,3 à 2 Md€ et plus | Déjà en partie financée par IPCEI-CIS |
| **Surcoût total de l'indépendance (hors bâtiments et usine)** | **≈ 1 à 3,5 Md€ sur 10 à 15 ans** | **[Déduit]** |
| Usine de pointe en Europe (si voulue) | 10 à 30 Md€ | Hors projet, voir l'étude sur la gravure |
| Accélérateurs d'IA ouverts compétitifs | Plusieurs Md€, très incertain | Voir 10.6 |

**[Déduit]** À l'échelle européenne, 1 à 3,5 Md€ sur 10 à 15 ans, c'est **moins d'un cinquième du fonds InvestAI de 20 Md€** annoncé le 9 février 2025 pour les AI Gigafactories ([Commission européenne](https://commission.europa.eu/topics/competitiveness/competitiveness-coordination-tool-projects/ai-gigafactories_en)) **[Vérifié pour le montant d'InvestAI]**. L'obstacle n'est pas tant l'argent que l'équipe (plusieurs centaines d'ingénieurs expérimentés) et le temps (10 ans au moins).

### 10.6 Le cas de l'IA

**[Déduit]** Une indépendance totale pour l'IA est hors de portée dans cette décennie. Mistral installe 13 800 GPU NVIDIA dans son site de Bruyères-le-Châtel (44 MW, financé par un prêt de 830 M$) et prévoit 1,2 Md€ pour un site en Suède ([heise](https://heise.de/-11242019), mars 2026) **[Vérifié]**. Aucun accélérateur ouvert, Vortex compris, n'approche ces performances. Le projet peut en revanche rendre ouvert et auditable **tout ce qui entoure les GPU** : processeur hôte, BMC, firmware, démarrage, réseau de gestion. Point à trancher : des cartes GPU du commerce à firmware fermé seraient contraires à ADR-011 et ADR-014 ; une exception propre aux serveurs d'IA, confinée par l'IOMMU, devrait faire l'objet d'une fiche.

### 10.7 Situation face aux acteurs et initiatives européens

| Acteur ou initiative | Ce qu'il fait | Relation possible avec le projet |
| :-- | :-- | :-- |
| **OVHcloud** | 44 datacenters, plus de 500 000 serveurs conçus en interne, 1,08 Md€ de chiffre d'affaires et 361 M€ d'investissements en 2025 ([résultats 2025](https://www.globenewswire.com/news-release/2025/10/21/3169916/0/en/OVHcloud-FY25-Results.html)) **[Vérifié]** | Client et partenaire naturel : il conçoit déjà ses serveurs ; un BMC ouvert ou un serveur de confiance s'intègre à son modèle. Ses serveurs restent aujourd'hui à processeurs x86 **[À vérifier]** |
| **Mistral AI** | Modèles d'IA et calcul, sur GPU NVIDIA, objectif 200 MW fin 2027 **[Vérifié, heise]** | Complémentaire : le projet ne remplace pas ses GPU, mais peut ouvrir la couche qui les entoure |
| **IPCEI-CIS** | Logiciel cloud et edge européen, 2,6 Md€ (public et privé) **[Vérifié]** | Couvre la couche « équivalents AWS » ; le projet apporte le matériel ouvert dessous |
| **Gaia-X** | Règles et labels de confiance pour partager des données | Pas de matériel ; le projet pourrait fournir le socle auditable qu'il présuppose **[Déduit]** |
| **EuroHPC, EPI, SiPearl** | Supercalculateurs et processeur européen Rhea1 (ARM sous licence) | Même objectif de souveraineté, mais ISA sous licence ; le projet apporte l'ISA ouverte et le firmware ouvert |
| **AI Gigafactories (InvestAI)** | 20 Md€ pour de très grands centres de calcul d'IA, premiers chantiers vers 2027 **[Vérifié]** | Les bâtiments et l'énergie se financent là ; le matériel de contrôle ouvert pourrait s'y ajouter |

**[Déduit]** Aucune de ces initiatives ne couvre aujourd'hui la couche **processeur ouvert + firmware ouvert + BMC ouvert**. C'est le trou que le projet peut combler, en complément des acteurs existants plutôt qu'en concurrence avec eux.

## 11. Points incertains et à vérifier

- Support du mode hyperviseur dans Microwatt (absent selon l'étude CPU, à reconfirmer).
- Niveau d'ISA minimal exigé par chaque distribution serveur récente (en particulier RHEL 10).
- Existence d'un PHY DDR5 et d'un SerDes 25 Gbit/s ouverts utilisables en ASIC.
- Statut de la *Protected Execution Facility* dans l'ISA 3.1 publiée.
- Disponibilité d'OpenTitan en puce discrète.
- Traitement des alimentations et des modules optiques au regard d'ADR-011.
- Compatibilité d'un emplacement OCP NIC 3.0 avec ADR-014.
- Compatibilité des brevets UCIe avec CERN-OHL-S ; sous-traitant d'assemblage avancé en Europe (APECS ?) ; accès d'un petit client à ESMC.
- Coût réel de conception d'une puce en 22 à 12 nm ; coût de création de blocs physiques ouverts (PHY DDR5, SerDes) ; écart réel de performance par watt.
- Traitement des cartes GPU à firmware fermé dans un serveur d'IA (ADR-011, ADR-014).

## Sources

- [LibreBMC, OpenPOWER Foundation (GitHub)](https://github.com/OpenPOWERFoundation/librebmc)
- [OpenPOWER Foundation, présentation de LibreBMC au OCP Global Summit](https://www.linuxfoundation.org/press/openpower-foundation-to-showcase-librebmc-a-fully-open-source-power-based-bmc-at-ocp-global-summit)
- [Corundum, carte réseau ouverte 100 Gbit/s (GitHub)](https://github.com/corundum/corundum)
- [Microwatt, prise en charge SMP dans Linux (linuxppc-dev, janvier 2025)](https://lists.ozlabs.org/pipermail/linuxppc-dev/2025-January/280925.html)
- [SiPearl Rhea1 (Tom's Hardware)](https://www.tomshardware.com/pc-components/cpus/sipearls-long-awaited-rhea-cpu-finally-gets-in-the-lab-opening-the-door-for-europes-first-sovereign-hpc-cpu-availability-of-rhea1-is-scheduled-for-end-of-2026-sipearl-vp-says-following-long-development-process)
- [ESMC, début des travaux à Dresde (TSMC)](https://pr.tsmc.com/english/news/3169)
- [Distributions Linux pour serveurs Power10 et Power11 (IBM)](https://www.ibm.com/docs/en/SSNSJL/liaam/liaamdistros_p10.html)
- [IPCEI-CIS (Commission européenne)](https://competition-policy.ec.europa.eu/state-aid/ipcei/approved-ipceis/cloud_en)
- [AI Gigafactories et InvestAI (Commission européenne)](https://commission.europa.eu/topics/competitiveness/competitiveness-coordination-tool-projects/ai-gigafactories_en)
- [OVHcloud, résultats 2025](https://www.globenewswire.com/news-release/2025/10/21/3169916/0/en/OVHcloud-FY25-Results.html)
- [Mistral, centres de données (heise)](https://heise.de/-11242019)
- [SiPearl, série A de 130 M€ (Bloomberg)](https://www.bloomberg.com/news/articles/2025-07-08/chipmaker-sipearl-raises-130-million-in-eu-sovereign-ai-push)
- [Coûts de conception par nœud (Silicon Analysts)](https://siliconanalysts.com/market-data/nre-design-cost)
- [Coût d'une usine 2 nm (TechSpot)](https://www.techspot.com/news/101319-2nm-capable-wafer-fab-come-28-billion-tag.html)
- [Coûts de construction des datacenters (Consultancy.eu)](https://www.consultancy.eu/news/14527/high-data-centre-construction-costs-put-europe-at-disadvantage-in-global-ai-race)
- Documents du projet : [étude CPU](etude-faisabilite-cpu.md), [architecture de la carte](architecture-carte.md), ADR-004, 007, 009, 011, 012, 014, 015, 016.
