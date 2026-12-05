# Architecture carte mère OpenPOWER + GPU Vortex + DSP (v0.1)

> **Document d'étude, pas une décision.** Ce texte rassemble des hypothèses et des pistes de travail. Les décisions du projet sont dans [`docs/decisions/`](../decisions/README.md) ; en cas de divergence, ce sont les fiches ADR qui font foi. Divergences connues au 5 décembre 2026 :
> - le module Wi-Fi 7 à firmware fermé (MT7925) proposé ici est contraire à ADR-008 et ADR-011 ; les pistes Wi-Fi à firmware libre sont privilégiées ;
> - le cœur CPU de départ retenu par ADR-001 est A2O ;
> - le lien entre puces (PCIe ou lien maison) n'est pas décidé (voir ADR-006) ;
> - l'exception pour les disques (SSD NVMe) est définie dans ADR-011.
>
> Source : document de travail du 4 décembre 2026, rédigé par Claude (assistant IA) pour Xavier Bertaux ([version en ligne](https://claude.ai/artifact/1fBMaE2Y5Vzd5m3Lrn1j3m)), copié ici le 5 décembre 2026. Le schéma bloc interactif de la version en ligne n'est pas reproduit ici. *English version: [board-architecture.md](board-architecture.md).*

## Résumé

La carte proposée se construit autour d'un SoC OpenPOWER relié par PCIe à un GPU Vortex et à un DSP audio, avec réseau filaire et sans-fil sur des puces du commerce. Une version entièrement open hardware est faisable pour le CPU, le GPU, le DSP, l'audio et le circuit imprimé. Le Wi-Fi 7 et le Bluetooth ne le sont pas aujourd'hui : il faut accepter un module fermé, isolé derrière un bus standard.

Le point le plus dur est l'objectif « 8 cœurs à 3,0 GHz ». Aucun cœur OpenPOWER ouvert n'atteint cette fréquence aujourd'hui ; c'est un objectif de puce gravée (ASIC) sur plusieurs années, pas d'un premier prototype. Le document propose donc deux étapes : un prototype sur FPGA, puis une cible ASIC.

Les passages marqués **[Hypothèse]** sont des choix faits sans réponse de Xavier Bertaux ; les questions sont regroupées à la fin.

## Schéma bloc

*(Schéma interactif « architecture de la carte · 3 puces ouvertes, 4 bus » disponible dans la version en ligne.)*

Le CPU a un lien maison dédié vers le GPU, le DSP et la puce d'entrées-sorties ; le GPU et le DSP échangent aussi directement pour l'audio. La puce d'E/S porte les SSD NVMe, l'USB, l'Ethernet et le Wi-Fi, sans commutateur PCIe. Chaque puce garde sa mémoire dédiée, que le CPU peut lire et écrire en priorité basse.

## CPU OpenPOWER

Le meilleur point de départ pour une vraie puce à 3 GHz est le cœur A2O d'IBM, publié en open source ; Microwatt sert au prototype FPGA et à l'écosystème logiciel. Aucun des deux n'implémente encore l'ISA 3.1 complète : la mise à niveau fait partie du travail.

| Cœur | ISA | Type | Fréquence connue | Usage proposé |
| --- | --- | --- | --- | --- |
| [A2O](https://github.com/OpenPOWERFoundation/a2o) (IBM, ouvert) | Power ISA 2.07, Book III-E ; à porter vers 3.0c ou 3.1 | Hors-ordre, SMT 1 ou 2 | Visait 3+ GHz en 45 nm ; IBM estime 2,4 à 3,9 GHz en 7 nm | Base du cœur de la future puce |
| [Microwatt](https://talospace.com/2025/01/microwatt-goes-multiprocessor.html) (OpenPOWER Foundation) | Power ISA 3.x, sans vecteurs | En ordre, simple, FPU ; SMP via l'option NCPUS | Ordre de 100 MHz sur FPGA (approximatif) | Prototype FPGA, boot Linux, mise au point du SoC |
| [Libre-SOC](https://www.tomshardware.com/news/libre-soc-releases-first-non-ibm-openpower-chip-in-decade) | Power ISA 3.0B + extension SVP64 | Petit SoC | Puce test 180 nm (2021) | Référence pour vecteurs, pas pour la perf |
| POWER10 / Power11 (IBM) | 3.1 | Haut de gamme | 4 GHz et plus | Pas d'RTL ouvert : hors cadre open hardware |

Microwatt se grave déjà : en décembre 2025, l'OpenPOWER Foundation et ChipFoundry ont fait fabriquer trois SoC Microwatt issus de leur [Design Challenge](https://www.linuxfoundation.org/press/openpower-foundation-and-chipfoundry-announce-winners-of-the-microwatt-design-challenge-advancing-open-source-power-hardware). C'est la voie la plus courte vers une première puce, mais à basse fréquence.

**Pour 8 cœurs à 3 GHz.** Il faut un nœud de 7 à 16 nm, une hiérarchie de caches partagée (L2 par cœur, L3 commun) et un réseau d'interconnexion cohérent. Ces blocs n'existent pas en open source pour OpenPOWER ; ce serait la plus grosse part du travail. Les PDK ouverts (SkyWater 130 nm, GF 180 nm, IHP 130 nm) ne permettent pas 3 GHz : la puce finale passera par un PDK commercial sous NDA, même si le RTL reste ouvert.

**[Hypothèse]** SoC CPU avec 2 canaux DDR5, un contrôleur PCIe Gen4 x16 au moins (GPU, DSP, réseau) et des E/S lentes (USB, SPI, I2C, UART). Aucun contrôleur DDR5 ni PCIe Gen4 complètement ouvert et validé en silicium n'existe aujourd'hui à ma connaissance ; LiteDRAM et LitePCIe couvrent le prototype FPGA.

## GPU Vortex et VRAM

Vortex est le bloc le plus mûr du projet : la version 3.0 (juin 2026) ajoute un vrai pipeline 3D et des flots de synthèse ASIC, ce qui colle à l'objectif d'une puce gravée.

Ce que [Vortex 3.0](https://www.techtimes.com/articles/318156/20260610/open-source-risc-v-gpu-vortex-30-adds-full-3d-pipeline-vulkan-asic-flows.htm) apporte, d'après l'annonce :

- Rasterizer, unités de texture et output merger en RTL SystemVerilog synthétisable.
- Vulkan via un pilote Mesa (`vortexpipe`), OpenCL via POCL 7.0, HIP via chipStar.
- Tensor cores (sparsité 2:4, WGMMA) et FPU native FP32/FP64.
- Flots ASIC Yosys et Synopsys, testés sur ASAP7 (7 nm), SAED14 et NanGate 15 nm.
- Un Command Processor qui lit un anneau de commandes en mémoire hôte : c'est l'interface naturelle avec le CPU.

Ce qui manque pour une carte graphique complète :

- **Contrôleur VRAM.** Vortex utilise un bus mémoire générique. **[Hypothèse]** VRAM en GDDR6 (2 à 4 puces, 8 à 16 Go) pour la puce finale, en DDR4 sur la carte FPGA. Aucun contrôleur ni PHY GDDR6 ouvert n'existe à ma connaissance ; c'est un bloc à acheter ou à écrire.
- **Sortie vidéo.** Il faut un contrôleur d'affichage (scan-out) et une sortie HDMI ou DisplayPort. Des contrôleurs ouverts simples existent (LiteVideo, DVI/HDMI 1.4 sur FPGA) ; HDMI 2.x et DisplayPort 1.4 exigent des licences et des PHY rapides.
- **Interface hôte (choix de Xavier Bertaux).** Le GPU est une vraie puce séparée, soudée sur la carte mère, avec sa VRAM dédiée. Liaison proposée : PCIe Gen4 x16. Le CPU accède à toute la VRAM par une fenêtre BAR redimensionnable (Resizable BAR), et le GPU lit l'anneau de commandes en mémoire système par DMA. Dans la puce GPU, l'arbitre du contrôleur VRAM donne la priorité aux cœurs Vortex ; les accès CPU passent en priorité basse, avec un quota minimal pour ne jamais être bloqués.
- **Pilote Linux ppc64le.** Le pilote Mesa existe, mais il faudra un pilote noyau DRM pour la carte réelle.

L'ISA de Vortex est RISC-V : le CPU OpenPOWER et le GPU auront deux jeux d'instructions. Ce n'est pas gênant, c'est le cas de tous les GPU actuels.

## DSP type DSP56001

> **Mise à jour du 2026-12-05 : tranché par ADR-017.** Le DSP sera basé sur **PULP** (cœurs RISC-V CV32E40P avec extensions DSP ouvertes Xpulp), et non sur un cœur DSP56300 écrit en salle blanche. Il n'existe aucun cœur matériel ouvert compatible DSP56000/56300, seulement des émulateurs logiciels. L'héritage DSP56001 est architectural, pas logiciel. Le texte ci-dessous est conservé pour l'historique.

Je n'ai trouvé aucun cœur ouvert compatible DSP56000 ; il faudra l'écrire. L'architecture est bien documentée et assez petite pour un projet de ce type.

Rappel du modèle d'après la [fiche du Motorola 56000](https://en.wikipedia.org/wiki/Motorola_56000) : mots de 24 bits en virgule fixe, deux accumulateurs de 56 bits, un espace programme et deux espaces de données séparés (X et Y), 33 MHz maximum à l'origine ; la famille 56300 a atteint 250 MHz. Des cœurs DSP ouverts existent pour d'autres familles (TMS320C54x sur [OpenCores](https://opencores.org/projects/oc54x), DSP16 de [jotego](https://github.com/jotego/jtdsp16)) et peuvent servir de modèle.

Trois options :

1. **Cœur compatible DSP56300 écrit en clean-room** (recommandé). Il reprend le code assembleur existant et l'esprit DSP56001. Cible réaliste : 400 à 800 MHz en 16 nm, avec 2 à 4 unités MAC. **[Hypothèse]** Les brevets Motorola de 1986 sont expirés ; le droit sur le nom et la documentation reste à vérifier.
2. **Cœur RISC-V avec extension DSP (P-extension)**. Plus simple côté outils (GCC, LLVM), mais on perd la compatibilité DSP56k.
3. **Faire l'audio sur le GPU Vortex**. Pas de puce de plus, mais une latence audio moins prévisible.

**Liaisons (choix de Xavier Bertaux).** Le DSP est une puce séparée avec sa propre petite mémoire (SRAM ou SDRAM, de l'ordre de quelques Mo). **[Hypothèse]** Il est relié en PCIe Gen3 x1 ou x2 : le CPU voit sa mémoire par une fenêtre BAR, et le DSP échange avec le GPU en PCIe peer-to-peer à travers un commutateur PCIe, sans passer par la RAM du CPU. Le DSP reste prioritaire sur sa propre mémoire. Côté audio, il pilote directement les ports I2S ou TDM vers le codec et le S/PDIF. Le CPU lui envoie des commandes par une file en mémoire, comme pour le GPU.

**Puces audio.** Un codec du commerce sur I2S (par exemple Cirrus Logic CS42448 ou TI PCM3168A pour du multicanal) n'est pas open hardware, mais il n'a pas de firmware et sa fiche technique est publique. **[Hypothèse]** C'est acceptable pour l'objectif « tout ouvert ».

## Sortie son 2.0 à 5.1

Oui, il faut un convertisseur numérique-analogique (CNA, ou DAC) entre le DSP et les prises jack : le DSP calcule des échantillons numériques, et le DAC les transforme en tension pour les enceintes. Un seul DAC 8 canaux couvre tout, du 2.0 au 5.1, et même au 7.1.

**Chaîne proposée.** DSP → bus TDM (8 canaux sur un seul fil de données) → DAC 8 canaux → filtres et amplis opérationnels → 3 prises jack 3,5 mm : avant gauche/droite, centre et caisson, arrière gauche/droite. En stéréo, seule la première prise sert.

| Rôle | Candidat | Caractéristiques | Firmware |
| --- | --- | --- | --- |
| DAC 8 canaux | [TI PCM1690](https://www.ti.com/product/PCM1690) | 24 bits, 8 à 192 kHz, I2S ou TDM, réglage par I2C ou SPI, 113 dB de dynamique ; en production (vérifié le 5 décembre 2026) | Aucun, seulement des registres |
| Codec 8 sorties + 6 entrées | Cirrus Logic CS42448 | DAC et ADC dans une seule puce | Aucun **[disponibilité à vérifier]** |
| ADC pour micro et entrée ligne | TI PCM186x ou équivalent | 2 à 4 canaux, I2S ou TDM | Aucun **[à vérifier]** |

**Autres sorties son.**

- **Par DisplayPort** : DisplayPort transporte jusqu'à 8 canaux en PCM non compressé. Le DSP envoie le son au GPU par leur lien direct, et l'écran ou l'ampli home cinéma le reçoit en 5.1 ou 7.1 sans compression ni licence.
- **S/PDIF optique ou coaxial** : en PCM, il ne transporte que la stéréo. Le 5.1 sur S/PDIF exige un flux compressé Dolby Digital ou DTS, dont les encodeurs sont sous licence. **[Hypothèse]** S/PDIF limité à la stéréo, ou retiré ; le 5.1 numérique passe par DisplayPort.

Toutes ces puces sont fermées mais n'ont pas de firmware, et leurs fiches techniques sont publiques : elles ne cassent pas l'objectif open hardware.

## Réseau RJ45, Wi-Fi 7 et Bluetooth

Le filaire peut être presque entièrement ouvert ; le Wi-Fi 7 et le Bluetooth Classic ne le peuvent pas aujourd'hui.

**Ethernet RJ45 (choix de Xavier Bertaux, voir ADR-007).** MAC open hardware intégré au SoC CPU (LiteEth, ou verilog-ethernet d'Alex Forencich), relié en RGMII à une PHY gigabit du commerce sans firmware : TI DP83867 ou Microchip KSZ9031. La PHY reste une puce fermée, mais rien n'y est chargé et sa fiche technique est publique.

**Wi-Fi 7.** Aucun Wi-Fi 7 open hardware n'existe. Le seul Wi-Fi ouvert connu, le projet openwifi sur FPGA et radio logicielle, s'arrête aux normes 802.11a/g/n. Il faut donc un module M.2 2230 (clé E) du commerce :

| Module | Wi-Fi | Bluetooth | Pilote Linux | Remarques |
| --- | --- | --- | --- | --- |
| [MediaTek MT7925](https://pipci.jeffgeerling.com/cards_network/mediatek-MT7925e-wifi-7.html) | Wi-Fi 7 sur PCIe | Sur USB, dans le même module | `mt7925e` (mt76), libre ; firmware fermé dans linux-firmware | Fonctionne hors x86 (Raspberry Pi 5) : bon signe pour ppc64le |
| [Intel BE200](https://pipci.jeffgeerling.com/cards_network/intel-be200-wifi-7.html) | Wi-Fi 7 sur PCIe | Sur USB | `iwlwifi`, libre ; firmware fermé | Fonctionne aussi sur Raspberry Pi |
| Qualcomm FastConnect 7800 (WCN7850) | Wi-Fi 7 | Bluetooth intégré | `ath12k`, libre ; firmware fermé | Moins courant en module M.2 seul |

**[Hypothèse]** MT7925 en premier choix. Le connecteur M.2 doit câbler les lignes PCIe et USB, sinon le Bluetooth ne fonctionne pas. Personne n'a encore testé ces modules sur OpenPOWER à ma connaissance : à vérifier sur une machine Talos II ou Blackbird. *(Note du 5 décembre 2026 : cette hypothèse est contraire à ADR-008 et ADR-011.)*

**Pistes à firmware libre, à étudier.** Elles sont bien plus lentes que le Wi-Fi 7, mais tout le logiciel est ouvert :

| Piste | Norme | Débit théorique max | Bandes | Interface | Firmware |
| --- | --- | --- | --- | --- | --- |
| AR7010 + AR9280 | 802.11n, 2x2 | 300 Mbit/s | 2,4 et 5 GHz | USB 2.0 | Libre ([open-ath9k-htc-firmware](https://github.com/qca/open-ath9k-htc-firmware/)) |
| AR7010 + AR9287 | 802.11n, 2x2 | 300 Mbit/s | 2,4 GHz | USB 2.0 | Libre |
| AR9271 | 802.11n, 1x1 | 150 Mbit/s | 2,4 GHz | USB 2.0 | Libre |
| openwifi (FPGA + radio logicielle) | 802.11a/g/n, 1 flux | Environ 72 Mbit/s en 20 MHz | 2,4 et 5 GHz | Dans le FPGA | RTL et logiciel ouverts |

Les débits sont les maxima des normes, de mémoire ; en pratique on obtient environ la moitié, et le bus USB 2.0 plafonne vers 250 Mbit/s utiles. Le pilote Linux [ath9k_htc](https://wireless.docs.kernel.org/en/latest/en/users/drivers/ath9k_htc.html) gère les modes station, moniteur, mesh et un mode point d'accès expérimental limité à 7 clients. Ces puces ne font pas de Bluetooth, et elles ne sont plus fabriquées : il faudra vérifier les stocks avant de les souder sur la carte.

**Bluetooth 5.1 à 5.4.** Il vient avec le module Wi-Fi ci-dessus, en firmware fermé. Pour un Bluetooth ouvert, la seule voie réaliste est le Bluetooth Low Energy seul : un microcontrôleur Nordic nRF5340 ou nRF54 avec le contrôleur open source de Zephyr, relié par UART en HCI. On perd alors le Bluetooth Classic (casques et enceintes audio A2DP), sauf avec LE Audio. La radio reste une puce fermée, mais tout le logiciel est ouvert.

## Liaisons entre puces : PCIe ou lien maison

PCIe n'est pas obligatoire entre le CPU, le GPU et le DSP, puisque les trois puces sont maison. Proposition : un protocole de liaison maison, indépendant de la couche physique, qui passe d'un bus parallèle large au début à un SerDes rapide ensuite, sans changer les pilotes. PCIe reste utile pour les périphériques du commerce (SSD NVMe, module Wi-Fi éventuel). Pas de slot d'extension (ADR-014).

**Le vrai goulot est la VRAM, pas le lien CPU-GPU.** Le GPU lit ses textures, ses tampons et ses résultats dans sa VRAM dédiée ; le lien vers le CPU ne transporte que les commandes, les chargements de données et les retours. C'est pourquoi un GPU de commerce perd peu de performance en jeu avec un lien moitié moins large. Le tableau donne des ordres de grandeur, calculés avec 0,015 à 0,06 octet de VRAM par opération flottante, rapport typique des GPU actuels **[estimation, de mémoire]**.

| Puissance GPU visée (FP32) | Débit VRAM nécessaire | Lien CPU-GPU confortable, par sens |
| --- | --- | --- |
| 0,5 TFLOPS (Vortex aujourd'hui, chiffre à vérifier) | 15 à 30 Go/s | 1 à 2 Go/s |
| 2 TFLOPS | 60 à 120 Go/s | 4 Go/s |
| 10 TFLOPS | 250 à 400 Go/s | 8 à 16 Go/s |
| 40 TFLOPS | 600 à 1 000 Go/s | 16 à 32 Go/s |

Une puce GDDR6 de 32 bits à 16 Gbit/s par broche fournit 64 Go/s ; quatre puces couvrent la ligne « 10 TFLOPS ».

**Options de liaison comparées**

| Option | Débit par sens | Ouvert ? | Pour | Contre |
| --- | --- | --- | --- | --- |
| PCIe (contrôleur LitePCIe) | 4 Go/s en Gen3 x4, 32 Go/s en Gen4 x16 | Contrôleur ouvert pour FPGA ; norme PCI-SIG payante | Pilotes Linux standard, compatible avec tout périphérique | Demande des SerDes 8 à 16 Gbit/s, absents des PDK ouverts |
| Pont puce à puce façon [OpenPiton](https://mmatl.github.io/files/2016-open-piton.pdf) | 2,8 Go/s au total avec 2 x 32 bits à 350 MHz ; plus en élargissant | Oui (OpenPiton) | Simple, faible latence, canaux virtuels et crédits déjà faits | Beaucoup de broches, pas standard |
| Bus parallèle large maison (ex. 128 bits DDR à 400 MHz) | Environ 12,8 Go/s | À écrire | Atteignable en 130 ou 180 nm sans SerDes | 150 à 300 broches, routage délicat sur la carte |
| OpenCAPI / OMI | 25 Gbit/s par ligne, environ 25 Go/s en x8 | Specs [transférées au CXL Consortium](https://www.theregister.com/2022/08/02/cxl_absorbs_opencapi/) en 2022 ; licence actuelle à vérifier | Cohérence mémoire CPU-accélérateur, déjà utilisé sur POWER9 et POWER10 | SerDes 25 Gbit/s non ouverts, écosystème figé |

**[Hypothèse] Proposition en couches.**

1. **Couche transaction, fixe et ouverte** : paquets de lecture, d'écriture et de message, canaux virtuels et contrôle de flux par crédits, sur le modèle du pont OpenPiton. Le CPU y voit toujours les mêmes fenêtres mémoire (VRAM, mémoire DSP) et les mêmes registres : les pilotes ne changent jamais.
2. **Couche physique interchangeable** : bus parallèle large pour le prototype FPGA et la première puce en 130 nm (de 3 à 13 Go/s), puis SerDes 16 à 32 Gbit/s par ligne sur la puce rapide (32 Go/s et plus en 8 lignes).
3. **Priorités mémoire** : chaque puce garde la priorité sur sa mémoire, comme Xavier Bertaux l'a demandé ; les accès qui arrivent par le lien passent en priorité basse.

Avec ce choix, le commutateur PCIe du schéma ne servirait plus qu'aux périphériques du commerce ; le schéma sera mis à jour quand Xavier Bertaux aura tranché.

## Topologie : des liens dédiés, pas un bus partagé

Le bus maison n'est pas partagé : le CPU a un lien point à point dédié vers chaque puce (GPU, DSP, puce d'E/S), chacun dimensionné pour son usage. Les SSD, l'USB et le réseau se partagent le lien de la puce d'E/S, mais chaque SSD y garde ses 4 lignes PCIe. Il n'y a pas de commutateur PCIe, car ces puces ont souvent un firmware.

| Lien | Débit utile nécessaire, par sens | Puce rapide : lignes SerDes à 32 Gbit/s | Première puce 130 nm : bus parallèle |
| --- | --- | --- | --- |
| CPU ↔ GPU | 16 à 32 Go/s | 4 à 8 lignes | 128 bits DDR à 400 MHz : 12,8 Go/s |
| CPU ↔ DSP | Moins de 1 Go/s (32 voies audio en 192 kHz et 32 bits = 25 Mo/s) | 1 ligne | 16 bits suffisent |
| CPU ↔ puce d'E/S | 8 à 16 Go/s | 4 lignes | 64 bits DDR à 400 MHz : 6,4 Go/s |
| GPU ↔ DSP (option) | Moins de 1 Go/s | 1 ligne | 16 bits |

Une ligne SerDes à 32 Gbit/s donne environ 4 Go/s par sens et utilise 4 broches (une paire différentielle par sens). Côté CPU, la puce rapide a donc besoin de 9 à 13 lignes, soit 36 à 52 broches, contre plusieurs centaines pour les bus parallèles de la première puce.

**Agrégation dans la puce d'E/S.**

| Périphérique | Lignes PCIe | Débit max par sens |
| --- | --- | --- |
| SSD NVMe Gen4 x4 (chacun) | 4 | Environ 7 Go/s |
| SSD NVMe Gen3 x4 (chacun) | 4 | Environ 3,5 Go/s |
| Ethernet 10 Gbit/s (si un jour) | — | 1,25 Go/s |
| USB 3 à 5 Gbit/s | 1 | 0,6 Go/s |
| Module Wi-Fi 7 M.2 | 1 | Moins de 1 Go/s |

**[Hypothèse]** La puce d'E/S a 3 ports PCIe hôte x4 pour 3 SSD, plus 2 lignes pour le Wi-Fi et l'USB 3, soit 14 SerDes. Le RAID logiciel (Linux md) tourne sur le CPU. Deux SSD Gen4 en RAID 0 donnent environ 14 Go/s : c'est la valeur qui dimensionne le lien CPU-E/S à 16 Go/s. Sur la première puce, le bus parallèle à 6,4 Go/s limite le total, mais reste au-dessus d'un SSD Gen3 seul.

## Périphériques : PCIe hôte, USB et stockage

Pour brancher un SSD NVMe ou un module Wi-Fi M.2, le CPU doit être hôte PCIe (root complex) ; c'est le point faible de l'open hardware aujourd'hui.

| Bloc | Projet ouvert | État | Limite |
| --- | --- | --- | --- |
| PCIe hôte | [openPCIE](https://github.com/mfkiwl/openPCIE) (chili-chips) | Root complex Gen2 sur FPGA Artix-7, début de mise en route | Dépend encore des blocs SerDes durs de Xilinx ; pas de cible ASIC annoncée |
| PCIe côté carte (endpoint) | [LitePCIe](https://github.com/enjoy-digital/litepcie) | Mûr : jusqu'à Gen3 x16 sur Xilinx UltraScale+ | Conçu comme endpoint ; mode hôte non documenté ; utilise les SerDes des FPGA |
| PHY PCIe pour ASIC | Aucun ouvert connu | — | SerDes 5 à 16 Gbit/s à acheter ou à développer |
| USB hôte | Contrôleur OHCI de SpinalHDL, intégré à LiteX | Fonctionne sur FPGA | USB 1.1 seulement (12 Mbit/s) **[de mémoire]** ; pas d'USB 2.0 ou 3 hôte ouvert connu |
| SATA | LiteSATA | Fonctionne sur FPGA Xilinx | Utilise les SerDes du FPGA ; débit SATA 3 Gbit/s ou 6 Gbit/s **[à vérifier]** |
| Carte SD, eMMC | LiteSDCard | Fonctionne sur FPGA, sans SerDes | Lent (quelques dizaines de Mo/s) mais entièrement ouvert et facile en 130 nm |

**[Hypothèse] Conséquences pour la carte.**

- **Choix de Xavier Bertaux : pas d'USB 1.1, d'eMMC ni de carte SD**, trop lents pour un ordinateur actuel. Il faut un SSD NVMe (ou SATA) et de l'USB rapide dès la première carte, donc un PCIe hôte et des SerDes dès le début.
- **PHY externes sans firmware : impasse.** Les puces PHY séparées qui auraient évité d'écrire un SerDes sont en fin de vie : [TI XIO1100](https://www.ti.com/product/xio1100) (PCIe Gen1 x1, 2,5 Gbit/s) est obsolète, [TI TUSB1310A](https://www.ti.com/product/tusb1310a) (USB 3.0 5 Gbit/s + USB 2.0 en ULPI) est « déconseillé pour les nouvelles conceptions ».
- **USB 2.0 (480 Mbit/s) reste simple** : une PHY ULPI externe sans firmware (Microchip USB3300 ou équivalent) suffit, reliée à un contrôleur hôte dans le SoC. Je ne connais pas de contrôleur hôte USB 2.0 (EHCI) ouvert et mûr : il est probablement à écrire **[à vérifier]**.
- **USB 3 et au-delà** : aucun contrôleur hôte xHCI ouvert connu. Voie pratique : une puce contrôleur USB 3 du commerce branchée en PCIe, à choisir parmi celles qui ne chargent pas de firmware **[à vérifier puce par puce]**.

**[Hypothèse] Trois chemins pour la première carte.**

1. **Puce d'entrées-sorties sur FPGA** (recommandé pour démarrer). Le CPU gravé en 130 nm garde le bus parallèle maison ; un FPGA avec SerDes intégrés (Xilinx Artix-7, ou Lattice ECP5-5G qui a une chaîne d'outils ouverte) fait le PCIe hôte avec openPCIE pour le NVMe et le contrôleur USB. Le RTL reste ouvert ; seuls les SerDes du FPGA ne le sont pas.
2. **SerDes maison dès la première puce.** PCIe Gen2 à 5 Gbit/s est difficile en 130 nm et demande plutôt un nœud de 28 à 65 nm ; c'est un projet analogique à part entière.
3. **SerDes sous licence** (Synopsys, Cadence ou autre) sur un nœud commercial. Rapide à intégrer, mais fermé et cher.

Sur la carte FPGA de test, tout cela existe déjà : les SerDes intégrés permettent d'essayer NVMe (openPCIE) et le lien GPU sans attendre la puce.

**Un microcontrôleur RISC-V pour gérer les entrées-sorties (idée de Xavier Bertaux).** C'est une bonne répartition du travail, à condition de mettre le cœur RISC-V *dans* la puce d'E/S plutôt que d'acheter un microcontrôleur (voir ADR-011).

- **Ce que fait le cœur** : un petit cœur ouvert (VexRiscv ou équivalent, quelques milliers de cellules logiques) exécute un firmware libre qui gère les protocoles lents et complexes : énumération et gestion de l'USB hôte, initialisation du PCIe, files de commandes NVMe, erreurs. Le contrôleur USB hôte devient alors beaucoup plus simple à écrire.
- **Ce qu'il ne fait pas** : les données passent par un chemin matériel direct (DMA) entre les périphériques et la mémoire du CPU, sinon le cœur limite le débit. Et il ne remplace pas le SerDes : la couche physique 5 Gbit/s et plus reste un bloc analogique.
- **Microcontrôleur du commerce** : possible pour l'USB 2.0 (certains MCU RISC-V intègrent l'USB haute vitesse **[à vérifier]**), mais la puce, sa ROM de démarrage et souvent ses bibliothèques sont fermées, et il n'a pas de PCIe pour le NVMe.

**[Hypothèse]** Puce d'E/S = SerDes + contrôleurs PCIe hôte et USB simplifiés + cœur RISC-V ouvert pour le firmware + moteur DMA vers le bus maison. Sur la première carte, tout cela tient dans le FPGA d'E/S.

## DMA, interruptions et isolation des périphériques

Trois contrôleurs sont nécessaires en plus des périphériques eux-mêmes ; tous peuvent être en logique ouverte dans les puces maison, sans ROM ni firmware caché.

| Bloc | Rôle | Point de départ ouvert | À faire |
| --- | --- | --- | --- |
| Contrôleur d'interruptions | Recevoir les interruptions (y compris les messages MSI du PCIe et du lien maison) et les répartir sur les 8 cœurs | XICS, déjà dans [Microwatt](https://talospace.com/2025/01/microwatt-goes-multiprocessor.html) avec un contrôleur par cœur | XIVE, le contrôleur des POWER9 et POWER10, gère mieux beaucoup de sources et la virtualisation ; pas de RTL ouvert connu, à évaluer |
| Moteurs DMA | Copier les données entre périphériques et mémoire sans occuper le CPU | Moteurs DMA de LiteX et de LitePCIe ; DMA du Command Processor de Vortex | Un DMA par périphérique (GPU, DSP, NVMe, USB, Ethernet) plutôt qu'un DMA central |
| IOMMU | Limiter chaque DMA aux zones mémoire que le système lui a ouvertes | Modèle POWER : tables TCE, déjà gérées par Linux ppc64 | Logique à écrire, relativement simple |

**Pourquoi l'IOMMU compte ici.** Sans elle, un périphérique peut lire ou écrire toute la mémoire. C'est le risque principal avec le module Wi-Fi 7 et son firmware fermé : l'IOMMU le confine à ses tampons, ce qui réduit fortement le risque de porte dérobée. **[Hypothèse]** L'IOMMU se place là où le lien maison entre dans le SoC CPU, pour couvrir le GPU, le DSP et la puce d'E/S d'un seul bloc.

## Sortie vidéo : DisplayPort

DisplayPort est le meilleur choix pour le projet, et il n'y a pas de convertisseur numérique-analogique à prévoir : HDMI et DisplayPort sont des liaisons numériques. Un convertisseur (RAMDAC) ne sert que pour une sortie VGA analogique.

**Chaîne de sortie dans le GPU.**

1. **Contrôleur d'affichage** : lit l'image en VRAM, gère la résolution, les plans et le curseur. Ouvert et simple à écrire (les générateurs vidéo de LiteX servent de point de départ).
2. **Encodeur DisplayPort** : paquets vidéo et audio, brouillage, codage 8b/10b, canal auxiliaire AUX pour lire l'écran (EDID) et entraîner le lien.
3. **Émetteurs série (SerDes)** : 1 à 4 lignes à 1,62, 2,7, 5,4 ou 8,1 Gbit/s selon la version.

**DisplayPort ou HDMI.**

|  | DisplayPort | HDMI |
| --- | --- | --- |
| Redevance | 0,20 $ par produit via le pool de brevets [Via LA](https://www.via-la.com/licensing-2/displayport), programme actif (liste de brevets mise à jour le 1er décembre 2026) | Adhésion annuelle et redevance par produit auprès de HDMI Licensing **[de mémoire, à vérifier]** |
| Accès à la norme | Réservé aux membres VESA, adhésion payante **[à vérifier]** ; d'anciennes versions circulent | Réservé aux adhérents |
| Ouverture du design | Encodeur publiable en open source | Implantations ouvertes existantes (DVI/HDMI 1.4 sur FPGA), mais usage commercial soumis à licence |

DisplayPort n'est donc pas libre de droits, mais il coûte peu et ne bloque pas un design ouvert.

**Cœurs DisplayPort existants.**

| Cœur | Version | Licence | Remarques |
| --- | --- | --- | --- |
| [FPGA_DisplayPort de Hamster](https://hackaday.com/2015/09/23/displayport-with-an-fpga) | DP 1.1 | Open source (licence exacte à vérifier) | VHDL, environ 10 000 lignes, sur Nexys Video ; « pas prêt pour la production » en 2015 |
| [Parretto DisplayPort](https://github.com/mfkiwl/DisplayPort) | DP 1.4a, émetteur et récepteur, jusqu'à HBR3 | Code visible mais usage commercial payant | Pas open hardware : bonne référence, pas une base |

**[Hypothèse] Version visée par étape.**

- **Carte FPGA** : DP 1.1 à 1.2 (2,7 à 5,4 Gbit/s par ligne) sur les SerDes du FPGA, en partant du cœur de Hamster. Cela suffit pour du 1080p et du 1440p.
- **Première puce 130 nm** : sans SerDes, pas de DisplayPort direct. La vidéo passerait par la puce d'E/S sur FPGA, ou par une puce émettrice DP externe (souvent à firmware, à vérifier).
- **Puce rapide** : DP 1.4 en 4 lignes HBR3 (32,4 Gbit/s), soit de la 4K à 120 Hz. Les mêmes SerDes que les liens maison.

**Compatibilité HDMI.** Un adaptateur actif DisplayPort vers HDMI branché sur l'écran suffit : la carte reste en DisplayPort pur et n'a pas de licence HDMI à payer. Ces adaptateurs contiennent une puce convertisseur, qui a souvent un firmware ; il reste dans l'adaptateur, hors de la carte. Un adaptateur passif (DP++) n'est pas une option : il oblige la carte elle-même à émettre du HDMI.

## Ce qui est ouvert, bloc par bloc

| Bloc | Candidat | RTL ou design ouvert | Ce qui reste fermé |
| --- | --- | --- | --- |
| Cœur CPU | A2O, Microwatt | Oui | Rien ; mais pas encore ISA 3.1 ni 3 GHz |
| Caches L2/L3 et interconnexion 8 cœurs | À écrire | Non disponible | À développer |
| Contrôleur DDR5, PCIe Gen4 | LiteDRAM, LitePCIe (FPGA) | Oui pour FPGA | PHY silicium à acheter ou écrire |
| GPU | Vortex 3.0 | Oui | Rien côté cœur |
| VRAM GDDR6 | Puces Micron ou Samsung | Non | Contrôleur et PHY à acheter ou écrire |
| Sortie vidéo | LiteVideo, HDMI 1.4 | Oui en basse résolution | HDMI 2.x et DisplayPort sous licence |
| DSP | PULP (CV32E40P + Xpulp), ADR-017 | Oui (Solderpad 0.51) | Rien |
| Codec audio | CS42448, PCM3168A | Non (puce) | Pas de firmware |
| Ethernet | LiteEth ou verilog-ethernet + PHY DP83867 ou KSZ9031 | MAC oui | PHY fermée, sans firmware |
| Wi-Fi 7 | MT7925 | Non | Puce et firmware (pistes Atheros : firmware libre ; openwifi : tout ouvert) |
| Bluetooth | Module Wi-Fi, ou nRF5340 + Zephyr | Logiciel BLE oui | Radio ; Bluetooth Classic fermé |
| Firmware de démarrage | Skiboot, Petitboot (comme sur Talos II) | Oui | Rien |
| Circuit imprimé | KiCad | Oui | Rien |

## Questions ouvertes et prochaines étapes

Questions pour Xavier Bertaux :

- [ ] Un module Wi-Fi 7 avec firmware fermé est-il acceptable, ou préfères-tu un Bluetooth LE seul, entièrement ouvert, et pas de Wi-Fi intégré ? *(Depuis tranché : voir ADR-008 et ADR-011.)*
- [x] Pour le DSP : compatibilité avec le code DSP56000/56300 existant, ou simplement « un DSP audio ouvert » (RISC-V + extension DSP) ? *(Tranché : PULP, voir ADR-017.)*
- [ ] Quel usage visé pour le GPU : affichage de bureau, jeux 3D, calcul (IA) ? Cela fixe la taille de VRAM et la sortie vidéo.
- [ ] Format de la carte : ATX, micro-ATX, mini-ITX ?
- [ ] Pour le prototype FPGA, as-tu déjà une carte FPGA ou un budget en tête ?
- [ ] Le DSP est-il relié au GPU pour l'audio par HDMI, pour des effets audio calculés par le GPU, ou les deux ?

Prochaines étapes proposées :

1. Prototype FPGA : Microwatt multi-cœurs + Vortex sur une ou deux cartes FPGA reliées en PCIe, Linux ppc64le qui démarre.
2. Écrire le cœur DSP et le tester avec un codec I2S sur FPGA.
3. Tester un module MT7925 sur une machine OpenPOWER existante (Talos II ou Blackbird).
4. Porter A2O vers l'ISA 3.1 et le synthétiser pour une première estimation de fréquence.
5. Première puce de test sur PDK ouvert (navette ChipFoundry ou IHP), avant la puce 3 GHz.

## Sources

- [A2O, dépôt OpenPOWER Foundation](https://github.com/OpenPOWERFoundation/a2o)
- [Microwatt goes multiprocessor, Talospace (janvier 2025)](https://talospace.com/2025/01/microwatt-goes-multiprocessor.html)
- [Microwatt Design Challenge, Linux Foundation (décembre 2025)](https://www.linuxfoundation.org/press/openpower-foundation-and-chipfoundry-announce-winners-of-the-microwatt-design-challenge-advancing-open-source-power-hardware)
- [Libre-SOC, Tom's Hardware (juillet 2021)](https://www.tomshardware.com/news/libre-soc-releases-first-non-ibm-openpower-chip-in-decade)
- [Vortex 3.0, TechTimes (juin 2026)](https://www.techtimes.com/articles/318156/20260610/open-source-risc-v-gpu-vortex-30-adds-full-3d-pipeline-vulkan-asic-flows.htm)
- [Motorola 56000, Wikipédia](https://en.wikipedia.org/wiki/Motorola_56000)
- [MediaTek MT7925 sur Raspberry Pi](https://pipci.jeffgeerling.com/cards_network/mediatek-MT7925e-wifi-7.html)
- [Intel BE200 sur Raspberry Pi](https://pipci.jeffgeerling.com/cards_network/intel-be200-wifi-7.html)
