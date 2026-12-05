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
  - **UCIe** (Universal Chiplet Interconnect Express) est le standard dominant de l'industrie. Sa spécification est publiée par un consortium ; **[À vérifier]** les conditions de licence et de brevets pour un projet ouvert sous CERN-OHL-S (ADR-009).
  - **Bunch of Wires (BoW)**, issu du groupe ODSA de l'Open Compute Project, est une spécification ouverte, simple, pensée pour des nœuds non avancés. **[À vérifier]** son état actuel.
  - **AIB** (Advanced Interface Bus), versé en open source par Intel à la CHIPS Alliance. **[À vérifier]** son activité actuelle.
  - Le choix devrait suivre la même règle que l'ISA : un **standard ouvert et commun**, sans variante maison. **[Déduit]**
- **Ordre de grandeur à vérifier** : un chiplet de 8 cœurs de type Microwatt amélioré en 22 nm, avec son cache, tiendrait vraisemblablement dans quelques dizaines de mm². **[À vérifier]** par une première synthèse sur le PDK visé.

### 4.3 Mémoire et fiabilité (RAS)

- **ECC obligatoire** (DDR5 RDIMM). Le contrôleur mémoire peut être ouvert (LiteDRAM sert de point de départ sur FPGA). **[À vérifier]** pour l'ASIC.
- **Verrou majeur : le PHY DDR5 (couche physique analogique).** Aucun PHY DDR4/DDR5 ouvert et éprouvé pour ASIC n'est connu à ce jour. C'est un verrou partagé avec la carte grand public. **[À vérifier]**
- **Fonctions RAS à prévoir** : correction et signalement d'erreurs, *scrubbing* mémoire, retrait de pages défectueuses, journal d'erreurs lisible par le BMC. Linux gère déjà ces mécanismes (EDAC). **[Déduit]**
- **Point d'attention** : IBM POWER10 a été critiqué pour du firmware fermé dans sa chaîne mémoire (tampon OMI), ce qui a conduit Raptor Computing à ne pas l'adopter. **[À vérifier]** Le projet doit garder un contrôleur mémoire intégré et sans firmware fermé.

### 4.4 Réseau 25 à 100 Gbit/s

- **Côté logique, l'ouvert existe** : [Corundum](https://github.com/corundum/corundum) est une carte réseau ouverte 10/25/100 Gbit/s sur FPGA, avec MAC et PHY ouverts à 10 et 25 Gbit/s ; le 100 Gbit/s sur FPGA AMD utilise toutefois le bloc CMAC du fabricant. **[Vérifié]** Licence à confirmer. **[À vérifier]**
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
| ESMC Dresde (TSMC, Bosch, Infineon, NXP) | 28 à 12 nm | Puce serveur de première génération | En construction depuis 2024 ([TSMC](https://pr.tsmc.com/english/news/3169)) ; production visée vers 2027 **[À vérifier]** |

**[Déduit]** Aucune fonderie européenne ne propose aujourd'hui de nœud inférieur à 12 nm. Une puce serveur compétitive (5 nm et moins) devrait être gravée hors UE ; le RTL ouvert et vérifiable limite ce risque, mais ne le supprime pas. Les chiplets (section 4.2) sont le moyen de rester plus longtemps sur des nœuds européens.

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

## 10. Points incertains et à vérifier

- Support du mode hyperviseur dans Microwatt (absent selon l'étude CPU, à reconfirmer).
- Niveau d'ISA minimal exigé par chaque distribution serveur récente (en particulier RHEL 10).
- Existence d'un PHY DDR5 et d'un SerDes 25 Gbit/s ouverts utilisables en ASIC.
- Licence exacte de Corundum.
- Statut de la *Protected Execution Facility* dans l'ISA 3.1 publiée.
- Disponibilité d'OpenTitan en puce discrète.
- Traitement des alimentations et des modules optiques au regard d'ADR-011.
- Compatibilité d'un emplacement OCP NIC 3.0 avec ADR-014.
- Calendrier de production d'ESMC Dresde.
- Choix et conditions de licence du standard de chiplets (UCIe, BoW, AIB) ; surface réelle d'un chiplet de 8 cœurs en 22 nm ; sous-traitant d'assemblage avancé en Europe.

## Sources

- [LibreBMC, OpenPOWER Foundation (GitHub)](https://github.com/OpenPOWERFoundation/librebmc)
- [OpenPOWER Foundation, présentation de LibreBMC au OCP Global Summit](https://www.linuxfoundation.org/press/openpower-foundation-to-showcase-librebmc-a-fully-open-source-power-based-bmc-at-ocp-global-summit)
- [Corundum, carte réseau ouverte 100 Gbit/s (GitHub)](https://github.com/corundum/corundum)
- [Microwatt, prise en charge SMP dans Linux (linuxppc-dev, janvier 2025)](https://lists.ozlabs.org/pipermail/linuxppc-dev/2025-January/280925.html)
- [SiPearl Rhea1 (Tom's Hardware)](https://www.tomshardware.com/pc-components/cpus/sipearls-long-awaited-rhea-cpu-finally-gets-in-the-lab-opening-the-door-for-europes-first-sovereign-hpc-cpu-availability-of-rhea1-is-scheduled-for-end-of-2026-sipearl-vp-says-following-long-development-process)
- [ESMC, début des travaux à Dresde (TSMC)](https://pr.tsmc.com/english/news/3169)
- [Distributions Linux pour serveurs Power10 et Power11 (IBM)](https://www.ibm.com/docs/en/SSNSJL/liaam/liaamdistros_p10.html)
- Documents du projet : [étude CPU](etude-faisabilite-cpu.md), [architecture de la carte](architecture-carte.md), ADR-004, 007, 009, 011, 012, 014, 015, 016.
