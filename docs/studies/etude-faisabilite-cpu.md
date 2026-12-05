# Étude de faisabilité : CPU OpenPOWER ISA 3.1, 8 cœurs, 3,0 GHz

> **Document d'étude, pas une décision.** Ce texte rassemble des hypothèses, des estimations et des pistes de travail. Les décisions du projet sont dans [`docs/decisions/`](../decisions/README.md) ; en cas de divergence, ce sont les fiches ADR qui font foi (par exemple, ADR-001 retient A2O comme cœur de départ, alors que cette étude recommande Microwatt pour le prototype).
>
> Source : document de travail du 4 décembre 2026, rédigé par Claude (assistant IA) pour Xavier Bertaux ([version en ligne](https://claude.ai/artifact/WeJjJ5wU88MpjQdrsPQVHk)), copié ici le 5 décembre 2026. *English version: [cpu-feasibility-study.md](cpu-feasibility-study.md).*

## Résumé et verdict

Un CPU OpenPOWER 8 cœurs entièrement ouvert est faisable, mais pas à 3,0 GHz avec les outils et PDK ouverts d'aujourd'hui. Avec un PDK ouvert (130 à 180 nm), la cible réaliste est de 50 à 200 MHz par cœur. Atteindre 3,0 GHz demande un nœud avancé (7 nm ou moins) sous accord de confidentialité, des millions d'euros de masques et une équipe de conception expérimentée.

- **Aucun cœur ouvert n'implémente l'ISA 3.1 complète aujourd'hui.** Microwatt est le meilleur point de départ (ISA 3.0, Linux, multi-cœurs, déjà gravé en 130 nm), mais il lui manque le vectoriel (VMX/VSX) et l'exécution dans le désordre.
- **La voie la plus solide vers une vraie puce** : prototyper sur FPGA, graver une puce de test sur un PDK ouvert, puis viser un nœud commercial pour la performance, avec un RTL qui reste ouvert.
- **Le 3,0 GHz doit être traité comme un objectif à long terme**, pas comme une exigence de la première puce.

## Hypothèses de travail

Ces hypothèses orientent toute l'étude. Chacune est à confirmer par Xavier Bertaux.

- **H1, cible finale** : une vraie puce gravée (ASIC). Le FPGA sert de banc de validation avant la gravure définitive. *Confirmé par Xavier Bertaux le 4 décembre 2026 (voir ADR-005).*
- **H2, « open hardware »** : le RTL, les scripts de conception et la carte sont publiés sous licence libre. Un PDK propriétaire pour la puce finale reste acceptable, comme pour d'autres projets ouverts gravés sur nœuds commerciaux. *À confirmer.*
- **H3, logiciel** : la puce doit faire tourner Linux ppc64le. Les distributions courantes demandent le niveau POWER8 avec vectoriel (VMX/VSX), ce qui pèse lourd sur le choix du cœur. *À confirmer.*
- **H4, budget et équipe** : projet de passionnés ou de petite équipe, sans budget de plusieurs millions au départ. *À confirmer.*
- **H5, chiffres non sourcés** : les ordres de grandeur marqués « approximatif » viennent de connaissances générales et doivent être revérifiés avant toute décision d'achat.
- **H6, ISA stricte** : le CPU reste strictement dans l'ISA OpenPOWER approuvée par l'OpenPOWER Foundation, sans instruction maison ni usage de l'espace sandbox. Les extensions non standard (comme SVP64 de Libre-SOC) sont donc exclues. *Confirmé par Xavier Bertaux le 4 décembre 2026 (voir ADR-004).*
- **H7, caches** : caches L2 et L3 cohérents obligatoires (exigence de Xavier Bertaux du 5 décembre 2026). Tailles et organisation proposées dans la section Caches, *à confirmer.*

## Comparatif des cœurs ouverts OpenPOWER

Microwatt est le point de départ recommandé : c'est le seul cœur ouvert maintenu qui boote Linux, gère plusieurs cœurs et a déjà été gravé.

| Cœur | ISA | Architecture | Fréquence connue | État en 2026 | Intérêt pour ce projet |
| --- | --- | --- | --- | --- | --- |
| [Microwatt](https://en.wikipedia.org/wiki/OpenPOWER_Microwatt) | 3.0, 64 bits | Dans l'ordre, pipeline, FPU, MMU sans hyperviseur, pas de vectoriel | ~100 MHz sur FPGA (approximatif) | Actif. Multi-cœurs via l'option NCPUS ([Talospace](https://talospace.com/2025/01/microwatt-goes-multiprocessor.html)). Puces gravées pour le [Microwatt Design Challenge](https://www.linuxfoundation.org/press/openpower-foundation-and-chipfoundry-announce-winners-of-the-microwatt-design-challenge-advancing-open-source-power-hardware) (décembre 2025) | Élevé : base du prototype et de la première puce |
| [A2O](https://github.com/OpenPOWERFoundation/a2o) | 2.07, Book III-E (embarqué) | Dans le désordre, 2 threads | 50 MHz sur FPGA ; estimation IBM 2,3 GHz en 45 nm et 2,4 à 3,9 GHz en 7 nm | Peu actif. Remplit presque un gros FPGA avec un seul thread ; ne boote pas Linux selon le dépôt | Moyen : source d'idées pour un cœur rapide, mais ISA à remettre à niveau (3.0 puis 3.1) |
| [A2I](https://en.wikipedia.org/wiki/IBM_A2) | 2.06 | Dans l'ordre, 4 threads SMT | 1,6 GHz en 45 nm (Blue Gene/Q, 18 cœurs) | Archivé | Faible : ISA ancienne, conçu en semi-custom IBM |
| [Libre-SOC](https://www.tomshardware.com/news/libre-soc-releases-first-non-ibm-openpower-chip-in-decade) | 3.0B (+ extensions SVP64 propres) | Dans l'ordre, puce de test | Non publiée | Puce de test en TSMC 180 nm (2021). Activité actuelle à vérifier | Faible : ses extensions SVP64 sortent de l'ISA approuvée (H6) |

Point clé : aucun de ces cœurs n'implémente l'ISA 3.1. L'ISA 3.1 définit des sous-ensembles de conformité ; le plus petit (SFFS, entier et flottant scalaires, sans vectoriel) est atteignable en partant de Microwatt. Le sous-ensemble « Linux » exige VMX/VSX, soit plusieurs années-personnes de travail (approximatif).

## FPGA contre ASIC

Le FPGA est indispensable pour valider la conception, l'ASIC est indispensable pour la performance. Les deux se suivent, ils ne s'opposent pas.

| Critère | FPGA | ASIC sur PDK ouvert (130–180 nm) | ASIC sur nœud commercial (22 nm à 5 nm) |
| --- | --- | --- | --- |
| Fréquence d'un cœur type Microwatt | ~50–150 MHz | ~50–200 MHz | ~0,8–3 GHz selon nœud et conception |
| Nombre de cœurs réaliste | 1 à 8 (8 sur un gros Virtex UltraScale+) | 1 à 2 par puce de test, surface limitée | 8 et plus |
| Coût d'entrée (approximatif) | 100 € à 10 000 € la carte | Quelques milliers à ~15 000 € par place sur navette | De ~100 000 € (navette 22 nm) à plus de 10 M€ (masques 7 nm et moins) |
| Correction d'une erreur | Recompilation en quelques heures | Nouvelle gravure, 6 à 12 mois | Nouvelle gravure, très coûteuse |
| Ouverture complète | Outils ouverts sur Lattice ECP5 ; outils propriétaires sur gros FPGA AMD | Totale : PDK, outils et RTL ouverts | RTL ouvert, PDK sous NDA |

Recommandation : prototype multi-cœur sur FPGA, puis une première puce de test sur PDK ouvert pour maîtriser le flot de conception, avant tout engagement sur un nœud commercial.

## Nœuds de gravure et PDK ouverts

Les trois PDK ouverts disponibles plafonnent à 130–180 nm, avec des cellules standard et des outils automatiques qui ne permettent pas d'approcher le gigahertz. Ils sont parfaits pour une première puce de test, pas pour la puce finale.

| PDK | Nœud | Accès et coût | Remarques |
| --- | --- | --- | --- |
| [GF180MCU via wafer.space](https://www.crowdsupply.com/wafer-space/gf180mcu-run-3) | 180 nm | 7 000 à 8 000 $ pour 1 000 puces de 20 mm² (run 3, dates non publiées) | Le moins cher par puce. Flot LibreLane fourni |
| SkyWater SKY130 (navettes ChipFoundry, ex-Efabless) | 130 nm | ~10 000 à 15 000 $ par projet (approximatif) | Microwatt y a déjà été porté. Plus grand écosystème |
| [IHP SG13G2](https://www.github.com/IHP-GmbH/IHP-Open-PDK) | 130 nm BiCMOS | Navettes académiques et [Tiny Tapeout](https://tinytapeout.com/news/ihp-pdk-partnership/) | Logique 1,2 V, 7 niveaux de métal. Bibliothèque de cellules encore limitée, PDK marqué « preview » par IHP |
| Nœuds commerciaux (GF 22FDX, TSMC 28/16/7 nm…) | 22 à 5 nm | Navettes MPW via Europractice ou courtiers ; PDK sous NDA | Seule voie vers le gigahertz. Le RTL peut rester ouvert, le dessin physique non |

Pour l'Europe, le passage par Europractice ou IHP est le plus simple pour un projet de recherche ou associatif (à vérifier selon le statut de Xavier Bertaux).

## Réalisme de la cible 3,0 GHz

3,0 GHz n'est pas réaliste pour une première puce ouverte ; c'est atteignable seulement en 7 nm ou moins, avec un cœur conçu pour cela. La fréquence dépend de trois facteurs à la fois : le nœud, la profondeur du pipeline et le type de conception (automatique ou manuelle).

| Scénario | Nœud | Cœur | Fréquence réaliste |
| --- | --- | --- | --- |
| Puce de test ouverte | 130–180 nm, PDK ouvert | Microwatt, flot automatique OpenROAD/LibreLane | 50–200 MHz (approximatif) |
| Puce intermédiaire | 22–28 nm commercial | Microwatt optimisé ou nouveau cœur, flot automatique | 0,8–1,5 GHz (approximatif) |
| Puce performante | 7 nm et moins | Cœur dans le désordre à pipeline long, type A2O remis à niveau | 2,4–3,9 GHz selon l'[estimation IBM pour A2O en 7 nm](https://github.com/OpenPOWERFoundation/a2o) |

Repères : IBM vise 2,3 GHz pour A2O en 45 nm, mais en conception semi-custom par une équipe expérimentée. Le Blue Gene/Q, en 45 nm avec le cœur A2I, tournait à 1,6 GHz ([IBM A2](https://en.wikipedia.org/wiki/IBM_A2)). Des processeurs commerciaux ont dépassé 3 GHz dès le 130 nm vers 2002, mais en conception entièrement manuelle et avec des pipelines très longs, hors de portée d'un flot ouvert.

Autre contrainte : 8 cœurs à 3,0 GHz consomment plusieurs dizaines de watts (approximatif), ce qui impose une alimentation et un refroidissement de niveau serveur sur la carte mère.

## Caches L2, L3 et cohérence multicœur

Aucun cœur OpenPOWER ouvert ne fournit aujourd'hui de L2 ni de L3 cohérents : c'est un bloc à intégrer, et le plus court chemin est de réutiliser le système P-Mesh d'OpenPiton plutôt que de le concevoir de zéro.

**Ce qui existe côté OpenPOWER**

- **Microwatt** : caches L1 instructions et données privés par cœur. Le L1 données est en écriture immédiate (write-through) et espionne toutes les écritures mémoire, ce qui assure la cohérence en petit SMP ([liste Libre-SOC, janvier 2022](https://lists.libre-soc.org/pipermail/libre-soc-dev/2022-January/004410.html)). Ce mécanisme sature au-delà de quelques cœurs : il ne tiendra pas pour 8 cœurs à haute fréquence.
- **A2O** : le dépôt publié contient le cœur et ses L1 ; les caches L2 des puces IBM d'origine n'ont pas été ouverts (à vérifier dans le dépôt).

**Projets ouverts réutilisables**

| Projet | Hiérarchie | Protocole | Branchement d'un cœur | Intérêt pour ce projet |
| --- | --- | --- | --- | --- |
| [OpenPiton P-Mesh](https://carrv.github.io/2019/papers/carrv2019_paper_12.pdf) | L1 du cœur, L1.5 privé, L2 partagé distribué en tranches avec répertoire | MESI par répertoire, 3 réseaux sur puce | Interface TRI prévue pour les L1 write-through (le cas de Microwatt), ou adaptateur AXI | Élevé : déjà utilisé avec SPARC et RISC-V sans toucher au cœur. Licences BSD, Apache 2.0, Solderpad |
| [BlackParrot BedRock](https://arxiv.org/pdf/2505.00962) | L1, L2 en tranches côté mémoire, répertoire CCE | Famille MSI à MOESIF, sans états transitoires | Lié à BlackParrot, à adapter | Moyen : bonne base d'étude, testé de 1 à 16 cœurs sur FPGA |
| Cache L2 de LiteX | Un L2 partagé simple devant la DRAM | Pas de cohérence entre cœurs | Bus Wishbone, déjà utilisé par Microwatt | Prototype FPGA uniquement |

OpenTitan n'a pas de hiérarchie multicœur et n'est pas utile ici.

**Architecture proposée (hypothèse H7, à valider)**

- **L1** : par cœur, 32 Ko instructions et 32 Ko données, gardés en write-through pour la compatibilité TRI.
- **L2** : privé par cœur, inclusif, 256 à 512 Ko (rôle du L1.5 de P-Mesh).
- **L3** : partagé entre les 8 cœurs, découpé en 8 tranches avec répertoire MESI, 4 à 16 Mo au total.
- **Atomiques** : les instructions lwarx/stwcx. de l'ISA Power se rapprochent des LR/SC de RISC-V, déjà gérés par P-Mesh dans le L1.5. Le modèle mémoire faible de Power est compatible avec ce schéma, mais les barrières (sync, lwsync, eieio) doivent être vérifiées une par une.

Limite : sur un PDK ouvert 130–180 nm, un L3 de plusieurs mégaoctets ne tient pas dans la surface d'une navette. La première puce de test n'aura que des L1 et un petit L2 ; le L3 complet arrive avec le nœud commercial.

## Plateforme FPGA de validation

Un CPU de 8 cœurs avec L1, L2 et L3 tient sur un gros FPGA de type Virtex UltraScale+ VU9P, vers 50 à 100 MHz. La plupart des chiffres de cette section sont des estimations à confirmer par une première synthèse.

**Ressources estimées (approximatif)**

- **Un cœur Microwatt avec FPU et MMU** : environ 15 000 à 25 000 LUT.
- **Une tuile P-Mesh (L1.5/L2 privé, tranche de L3 avec répertoire, routeurs du réseau sur puce)** : environ 30 000 à 40 000 LUT en plus.
- **Total pour 8 tuiles + contrôleur DDR4 + périphériques** : environ 500 000 à 600 000 LUT, soit la moitié d'un VU9P (environ 1,18 million de LUT).
- **L3 en mémoire interne** : le VU9P offre environ 270 Mbit d'UltraRAM (environ 33 Mo bruts). Un L3 de 8 à 16 Mo y tient pour les données, les étiquettes et le répertoire allant en BRAM.
- **Fréquence attendue** : 50 à 100 MHz pour le système complet. Pour comparaison, Microwatt seul tourne à 25–55 MHz sur de petits FPGA avec outils ouverts ([liste Libre-SOC, février 2022](https://lists.libre-soc.org/pipermail/libre-soc-dev/2022-February/004435.html)). C'est suffisant pour valider la logique et booter Linux, pas pour mesurer la performance finale.

**Cartes candidates**

| Carte | FPGA | Configuration testée | Chaîne d'outils | Prix (approximatif) |
| --- | --- | --- | --- | --- |
| ULX3S ou carte Versa ECP5 | Lattice ECP5 45k–85k | 1 cœur, L1 seulement | Ouverte (Yosys, nextpnr) | 150 à 400 € |
| Digilent Genesys 2 | Kintex-7 325T | 1 à 2 tuiles P-Mesh ([OpenPiton](https://www.github.com/therbom/openpiton) y place 2 tuiles Ariane) | Vivado gratuit ; outils ouverts partiels (F4PGA, openXC7) | 1 000 à 1 500 € |
| AMD VCU118 | Virtex UltraScale+ VU9P | 4 à 8 tuiles + L3 | Vivado, licence liée à la carte (à vérifier) | 8 000 à 10 000 € |
| AMD Alveo U250 (carte PCIe) | Virtex UltraScale+ VU13P | 8 tuiles avec marge | Vivado | 8 000 à 10 000 € |
| Carte à VU19P (HiTech Global, etc.) | Virtex UltraScale+ VU19P | 8 tuiles et plus, ou plusieurs puces partielles | Vivado, licence Enterprise | Plus de 30 000 € |

Recommandation : développer le cœur sur une carte ECP5 avec la chaîne ouverte, puis valider le système 8 cœurs complet sur une VCU118 ou une Alveo U250. Aucune chaîne ouverte ne cible encore les Virtex UltraScale+ ; Vivado reste incontournable pour cette étape, ce qui n'empêche pas le RTL de rester ouvert.

## Chiffrage de la gravure et effet du volume

Le modèle par précommandes fonctionne : à partir d'environ 10 000 puces, le coût des masques devient minoritaire dans le prix d'une puce, quel que soit le nœud. Les navettes partagées (MPW) servent aux prototypes ; la production passe par un jeu de masques dédié.

**Navettes partagées pour les prototypes (tarifs 2026)**

| Offre | Nœud | Prix | Remarques |
| --- | --- | --- | --- |
| [wafer.space GF180MCU](https://www.crowdsupply.com/wafer-space/gf180mcu-run-3) | 180 nm, PDK ouvert | 7 000 à 8 000 $ pour 1 000 puces de 20 mm² | Le moins cher de loin pour une puce de test 1 cœur |
| [Europractice, IHP SG13G2 offre open source](https://europractice-ic.com/schedules-prices-2026/) | 130 nm, PDK ouvert, Allemagne | 2 800 €/mm² (condition liée à une surface cumulée de plus de 100 mm², à clarifier) | Fabricant européen, pertinent pour la souveraineté |
| [Europractice, IHP SG13G2 MPW standard](https://europractice-ic.com/schedules-prices-2026/) | 130 nm | 6 205 à 7 300 €/mm², minimum 0,8 mm² | 4 navettes en 2026 (mai, juillet, septembre, décembre) |
| [Europractice, GlobalFoundries 22FDX](https://europractice-ic.com/schedules-prices-2026/) | 22 nm FD-SOI, Dresde | 16 200 à 17 820 €/mm², minimum 4 mm² | Fabriqué en Allemagne, PDK sous NDA, 8 navettes en 2026 |
| [Europractice, TSMC 28 nm](https://europractice-ic.com/schedules-prices-2026/) | 28 nm | Environ 8 500 à 10 600 € pour 1 mm² (mini@sic) | PDK sous NDA, 8 navettes en 2026 |

Une navette ne livre que quelques dizaines de puces : graver un CPU 8 cœurs de 80 mm² sur la navette IHP coûterait environ 220 000 à 580 000 € pour une poignée d'exemplaires. Au-delà des prototypes, un jeu de masques dédié est moins cher.

**Jeu de masques complet par nœud** (estimations d'industrie, [Silicon Analysts, août 2026](https://siliconanalysts.com/guide/foundry-engagement))

| Nœud | Jeu de masques | Prix d'une plaquette |
| --- | --- | --- |
| 130 nm | ~150 000 $ | ~1 800 $ |
| 65 nm | 300 000 à 500 000 $ | ~2 500 $ |
| 40 nm | 500 000 à 800 000 $ | ~3 000 $ |
| 28 nm | 800 000 à 1 500 000 $ | ~3 000 $ |
| 16/12 nm | 2 à 3 M$ | ~4 500 $ |
| 7 nm | 3 à 5 M$ | ~9 500 $ |

**Coût unitaire selon le volume (estimation, en dollars)**

Hypothèses : puce 8 cœurs de 80 mm² en 130 nm (sans vrai L3), 50 mm² en 28 nm et 70 mm² en 7 nm (avec L3) ; rendement de 70 %, 85 % et 80 % ; boîtier et test de 5 $, 20 $ et 30 $ par puce. Masques au milieu des fourchettes ci-dessus.

| Nœud | Silicium par puce | 1 000 puces | 10 000 puces | 100 000 puces |
| --- | --- | --- | --- | --- |
| 130 nm (IHP, PDK ouvert) | ~8 $ | ~165 $ | ~30 $ | ~15 $ |
| 28 nm | ~3 $ | ~1 220 $ | ~145 $ | ~35 $ |
| 7 nm | ~13 $ | ~4 040 $ | ~445 $ | ~85 $ |

Ces chiffres ne couvrent que la fabrication. Il faut y ajouter les coûts fixes de conception : licences d'outils de conception pour les nœuds commerciaux, blocs d'interface (contrôleurs DDR4/DDR5, PCIe) qui n'existent pas en version ouverte à ces nœuds, et vérification. En 7 nm, ces coûts dépassent souvent celui des masques (estimation).

Conditions d'accès : TSMC ne travaille en direct qu'au-delà d'environ 1 000 plaquettes par an ; en dessous, il faut passer par un intermédiaire (Europractice ou un centre de conception agréé), accessible dès 1 à 25 plaquettes. Pour un premier volume de précommandes, le 130 nm d'IHP est le seul nœud où tout reste ouvert et européen ; le 22FDX de GlobalFoundries à Dresde est la marche européenne suivante.

## Feuille de route proposée

Cinq étapes, chacune validée avant de passer à la suivante. Les durées sont des estimations grossières pour une petite équipe.

1. **Prototype FPGA (6 à 12 mois)** : Microwatt en 1 cœur sur ECP5, puis 4 à 8 cœurs avec P-Mesh et L3 sur VCU118 ou Alveo U250, Linux qui démarre, bus vers mémoire DDR et périphériques simples. Critère de sortie : Linux multi-cœur stable.
2. **Montée vers l'ISA 3.1 (12 à 24 mois, en parallèle)** : instructions préfixées et autres ajouts 3.1 pour viser le sous-ensemble SFFS, puis VMX/VSX si Linux standard est requis (H3). Critère : passage des tests de conformité de l'OpenPOWER Foundation.
3. **Première puce de test (6 à 12 mois)** : 1 cœur sur GF180 ou SKY130, environ 7 000 à 15 000 $. Objectif : maîtriser le flot ouvert, pas la performance.
4. **Puce 8 cœurs intermédiaire** : nœud 22–28 nm, cible 1 GHz environ, budget de l'ordre de quelques centaines de milliers d'euros (approximatif). Demande des partenaires (université, fondation, industriel).
5. **Puce performante 3,0 GHz** : nœud 7 nm ou moins, cœur dans le désordre. Projet de plusieurs millions d'euros et de plusieurs années.

## Questions ouvertes pour Xavier Bertaux

- [ ] Un PDK propriétaire (sous NDA) est-il acceptable pour la puce finale, si le RTL et la carte restent ouverts ? (H2)
- [ ] Faut-il faire tourner une distribution Linux ppc64le standard (Debian, Fedora), ce qui impose le vectoriel VMX/VSX ? (H3)
- [ ] Quel budget et quelle équipe sont envisageables, et existe-t-il un partenaire possible (université, association, entreprise) ? (H4)
- [ ] Le 3,0 GHz est-il une exigence ou un objectif à long terme ? Une première puce vers 1 GHz conviendrait-elle ?
- [ ] Quelle carte FPGA as-tu déjà, ou quel budget pour en acheter une ?
- [ ] Les tailles de cache proposées (L2 privé 256–512 Ko par cœur, L3 partagé 4–16 Mo) te conviennent-elles, ou as-tu une référence en tête ? (H7)

## Sources

Pages consultées le 4 décembre 2026.

- [OpenPOWER Microwatt, Wikipédia](https://en.wikipedia.org/wiki/OpenPOWER_Microwatt)
- [Microwatt goes multiprocessor, Talospace](https://talospace.com/2025/01/microwatt-goes-multiprocessor.html)
- [Microwatt Design Challenge, Linux Foundation (décembre 2025)](https://www.linuxfoundation.org/press/openpower-foundation-and-chipfoundry-announce-winners-of-the-microwatt-design-challenge-advancing-open-source-power-hardware)
- [Dépôt A2O, OpenPOWER Foundation](https://github.com/OpenPOWERFoundation/a2o)
- [A Deep Dive into A2I and A2O, OpenPOWER Foundation](https://openpower.foundation/blog/a-deep-dive-into-a2i-and-a2o)
- [IBM A2, Wikipédia](https://en.wikipedia.org/wiki/IBM_A2)
- [Libre-SOC, Tom's Hardware (juillet 2021)](https://www.tomshardware.com/news/libre-soc-releases-first-non-ibm-openpower-chip-in-decade)
- [IHP Open PDK SG13G2](https://www.github.com/IHP-GmbH/IHP-Open-PDK)
- [wafer.space GF180MCU Run 3, Crowd Supply](https://www.crowdsupply.com/wafer-space/gf180mcu-run-3)
- [Microwatt L1 cache snoop idea for future SMP, liste Libre-SOC](https://lists.libre-soc.org/pipermail/libre-soc-dev/2022-January/004410.html)
- [OpenPiton + Ariane et P-Mesh, CARRV 2019](https://carrv.github.io/2019/papers/carrv2019_paper_12.pdf)
- [The Open-Source BlackParrot-BedRock Cache Coherence System, arXiv](https://arxiv.org/pdf/2505.00962)
- [Libre-SOC, FPGAs progress (février 2022)](https://lists.libre-soc.org/pipermail/libre-soc-dev/2022-February/004435.html)
- [OpenPiton, cartes FPGA prises en charge](https://www.github.com/therbom/openpiton)
- [Europractice, tarifs et calendrier des navettes 2026](https://europractice-ic.com/schedules-prices-2026/)
- [Silicon Analysts, Foundry Engagement Guide (août 2026)](https://siliconanalysts.com/guide/foundry-engagement)
