# Étude : filières de gravure (Europe et Taïwan) pour le CPU OpenPOWER

> **Document d'étude, pas une décision.** Ce texte rassemble des faits sourcés, des estimations et des pistes de travail. Les décisions du projet sont dans [`docs/decisions/`](../decisions/README.md) ; en cas de divergence, ce sont les fiches ADR qui font foi.
>
> *Version anglaise : [foundry-options.md](foundry-options.md).*
>
> **Date de l'étude : 5 décembre 2026.** Les prix et calendriers de l'industrie changent vite : chaque chiffre est daté et doit être revérifié avant toute décision d'achat.

Légende utilisée dans tout le document :

- **[Vérifié]** : fait lu dans la source citée, à la date indiquée.
- **[Déduit]** : estimation ou raisonnement de l'auteur à partir de sources, sans mesure sur notre propre conception.
- **[À vérifier]** : point plausible mais pas confirmé par une source lue pour cette étude.

Demandée par Xavier Bertaux le 5 décembre 2026, après la question « la gravure devra se faire sur combien ? », puis élargie à Taïwan : *« la gravure n'influence pas le firmware ; on prend juste le risque que la géopolitique s'en mêle et que cela bloque, mais nous aurions quand même la solution de repli sur une gravure européenne. »*

---

## 1. Résumé

- **Le chemin en trois marches tient, mais les fréquences annoncées dans la discussion étaient trop optimistes.**
  - **130 nm chez IHP (Allemagne)** : quelques dizaines de MHz, pas quelques centaines. Une puce RISC-V 64 bits capable de démarrer Linux, entièrement produite avec des outils libres sur ce procédé, atteint 77 à 97 MHz. **[Vérifié]**
  - **22 nm FD-SOI chez GlobalFoundries à Dresde** : environ 1 GHz pour un cœur simple dans l'ordre. Un cœur comparable à Microwatt y est validé à 0,9 GHz dans le pire cas et monte à 1,7 GHz sur silicium sous tension élevée. **[Vérifié]** Pour Microwatt : 0,6 à 1,2 GHz. **[Déduit]**
  - **3 GHz** demande un cœur dans le désordre à pipeline long **et** une équipe expérimentée en conception physique. C'est envisageable en 16/12 nm, plus confortable en 7 nm et moins. **[Déduit]**
- **ESMC (TSMC à Dresde) est confirmé pour le 28/22 nm et le 16/12 nm, avec une production visée en 2027.** **[Vérifié]** Il grave les procédés de TSMC : une même conception pourrait viser Taïwan et Dresde. C'est la meilleure piste de « double chemin » à coût modéré. **[À vérifier]** auprès de TSMC.
- **« Rien sous 7 nm en Europe » est à corriger.** Intel grave en Irlande son procédé Intel 3, le plus avancé fabriqué en Europe, mais pour ses propres processeurs ; l'accès d'un client extérieur n'est pas documenté. **[Vérifié pour le procédé, À vérifier pour l'accès]** GlobalFoundries prépare à Dresde « FDX Fusion », un FD-SOI de classe 7 nm, avec un premier PDK mi-2027 et une production en 2028. **[Vérifié]**
- **Seul IHP offre aujourd'hui une filière européenne entièrement ouverte** (PDK ouvert, outils libres, navettes dédiées aux projets open source). Tous les autres nœuds, européens ou taïwanais, ont un PDK sous accord de confidentialité ; le RTL reste ouvert, le dessin physique non. **[Vérifié]**
- **Taïwan apporte la performance, l'Europe la sécurité d'approvisionnement.** Comme le dit Xavier, la gravure ne change ni le RTL, ni l'ISA, ni le firmware. Le coût du double chemin dépend du choix : faible si les deux fonderies utilisent le même procédé TSMC (Taïwan et ESMC), élevé si le repli se fait sur une autre fonderie (GF 22FDX), car il faut refaire la conception physique, les masques et la qualification (section 7).

---

## 2. Rappel de ce qu'il faut graver

Hypothèses reprises de l'[étude CPU](etude-faisabilite-cpu.md) et de l'[étude serveur](declinaison-serveur.md) **[Déduit]** :

- **Puce grand public** : 8 cœurs, L1 privés, L2 de 256 Ko par cœur, L3 partagé de 8 Mo, contrôleur mémoire DDR, E/S rapides.
- **Chiplet** : la même puce de 8 cœurs servirait au poste client (1 chiplet) et au serveur (4 à 8 chiplets).
- **Cœur** : Microwatt pour la première puce (ADR-012), puis un cœur dans le désordre développé en parallèle pour viser 3 GHz.

---

## 3. Les filières européennes

### 3.1 IHP, Francfort-sur-l'Oder (Allemagne) : 130 nm, PDK ouvert

| Point | Constat |
| :-- | :-- |
| Procédés | SG13G2 (BiCMOS 130 nm) et SG13CMOS (CMOS 130 nm), plaquettes de 200 mm. **[Vérifié]** pour les procédés ([Europractice 2026](https://europractice-ic.com/schedules-prices-2026/)), **[À vérifier]** pour le diamètre de plaquette |
| Ouverture | [PDK ouvert sur GitHub](https://www.github.com/IHP-GmbH/IHP-Open-PDK), compatible avec LibreLane / OpenROAD. **[Vérifié]** |
| Navettes open source 2026 | SG13G2 open source : 2 800 €/mm² (une navette, 7 septembre 2026). SG13CMOS / SG13CMOS5L open source : 1 000 à 1 500 €/mm² (trois navettes : mars, juin, octobre). Conditions de surface cumulée (plus de 100 ou 150 mm² sur la navette), à clarifier avec Europractice. **[Vérifié]** ([Europractice, consulté le 5 décembre 2026](https://europractice-ic.com/schedules-prices-2026/)) |
| Navettes standard | SG13G2 : 5 110 à 7 300 €/mm² selon le statut, minimum 0,8 mm², 40 puces livrées. **[Vérifié]** |
| Programme gratuit | IHP offre des places gratuites sur navette pour des projets non commerciaux, publiés sous licence libre, de moins de 2 mm². **[Vérifié]** ([Hackster](https://www.hackster.io/news/ihp-offers-open-source-chip-designs-a-shot-at-a-free-130nm-bicmos-production-run-b88d98620be9), article non daté, environ 2025) |
| Chiplets | IHP publie un kit ouvert d'assemblage 2,5D (Open ADK, format « .chiplet » libre de droits) sur son interposeur IntM4TM2, présenté en juillet 2026. **[Vérifié]** ([Leibniz](https://www.leibniz-gemeinschaft.de/en/about-us/whats-new/news/forschungsnachrichten-single/newsdetails/offenes-chiplet-design)). Interposeur IntM4TM2 : 720 à 900 €/mm² en navette. **[Vérifié]** |
| Fréquence mesurée | Basilisk (ETH Zurich, 2024) : SoC RISC-V 64 bits capable de démarrer Linux, 1,1 million de portes, 34 mm², **77 MHz** (97 MHz avec un réglage plus agressif), synthèse et placement-routage avec Yosys et OpenROAD. Les auteurs estiment être à moins de 50 % des outils commerciaux. **[Vérifié]** ([arXiv 2406.15107](https://arxiv.org/html/2406.15107v1)) |

**Pour le projet [Déduit]** : Microwatt avec FPU, MMU et caches L1 tiendrait dans environ 10 à 20 mm² et tournerait vers 40 à 100 MHz. Une puce 8 cœurs avec L3 n'a pas de sens à ce nœud (plusieurs centaines de mm²). IHP sert à :

1. maîtriser le flot ouvert de bout en bout sur un vrai cœur Microwatt ;
2. tester des blocs isolés (FPU, cache, lien entre chiplets) dans le programme gratuit de moins de 2 mm² ;
3. démontrer une puce 1 à 2 cœurs entièrement ouverte et européenne, un argument fort pour la mission.

Coût d'une puce de test Microwatt de 15 mm² **[Déduit]** : environ 15 000 à 23 000 € en SG13CMOS open source, environ 42 000 € en SG13G2 open source, si les conditions de surface cumulée sont remplies.

### 3.2 GlobalFoundries, Dresde (Allemagne) : 22 nm FD-SOI (22FDX)

| Point | Constat |
| :-- | :-- |
| Procédé | 22 nm FD-SOI (22FDX), fabriqué à Dresde. **[Vérifié]** ([étude CPU](etude-faisabilite-cpu.md), [heise](https://heise.de/-10434816)) |
| Ouverture | PDK sous accord de confidentialité ; bibliothèques de cellules et mémoires fournies par GF ou des tiers. Le RTL reste ouvert. **[Vérifié]** OpenROAD peut en principe travailler sur un PDK sous NDA, mais la plupart des puces 22FDX publiées utilisent des outils commerciaux. **[À vérifier]** |
| Navettes 2026 | 16 200 à 17 820 €/mm², minimum 4 mm², 8 navettes par an ; mini@sic (universités) 21 800 à 23 980 €/mm² dès 1 mm². **[Vérifié]** ([Europractice](https://europractice-ic.com/schedules-prices-2026/)) |
| Production | Plaquette 22/12FDX : environ 3 200 $ (fourchette 2 500 à 3 900 $), estimation 2026. Jeu de masques 22 nm : non publié ; environ 1 à 1,5 M$ par analogie avec 28 nm (1 M$) et 12 nm (1,4 M$). **[Vérifié]** pour les plaquettes et les nœuds voisins ([Silicon Analysts](https://siliconanalysts.com/data/wafer-pricing)), **[Déduit]** pour les masques 22 nm |
| Capacité et avenir | Projet SPRINT de 1,1 Md€ : plus d'un million de plaquettes par an fin 2028. « FDX Fusion », FD-SOI de classe 7 nm : démonstrateur début 2027, PDK initial mi-2027, production en 2028, sous réserve d'un financement IPCEI. **[Vérifié]** ([Unite.AI, 9 octobre 2026](https://unite.ai/globalfoundries-tops-out-dresden-fab-expansion-and-unveils-fdx-fusion)) |
| Fréquence mesurée | Ariane (cœur RISC-V 64 bits, 6 étages, dans l'ordre, capable de démarrer Linux, proche de Microwatt par sa complexité) : validé à 902 MHz dans le pire cas (0,72 V, 125 °C) ; 220 MHz à 1,7 GHz mesurés sur silicium entre 0,5 et 1,15 V. Cœur sans caches : 210 000 portes. **[Vérifié]** ([Zaruba et Benini, 2019](https://arxiv.org/pdf/1904.05442)) |

**Pour le projet [Déduit]** : Microwatt atteindrait 0,6 à 1,2 GHz (son pipeline n'a pas été optimisé pour la fréquence) ; un cœur dans le désordre bien conçu, 1,2 à 2 GHz. Une puce 8 cœurs avec L2 et L3 ferait environ 40 à 60 mm². Une navette de test de 8 à 10 mm² (2 cœurs) coûterait environ 130 000 à 180 000 €. C'est la **première vraie puce européenne crédible**, et le nœud « de repli » naturel. Le FD-SOI permet aussi de régler la tension de substrat pour gagner en vitesse ou en consommation.

À retenir : le **12 nm (12LP+) de GlobalFoundries** est aussi proposé en navette (25 000 à 27 500 €/mm², minimum 4 mm²) **[Vérifié]**, mais il est fabriqué aux États-Unis (Malta), pas à Dresde. **[À vérifier]**

### 3.3 ESMC, Dresde (Allemagne) : procédés TSMC 28/22 nm et 16/12 nm

| Point | Constat |
| :-- | :-- |
| Actionnaires | TSMC (majoritaire), Bosch, Infineon, NXP. **[Vérifié]** ([Tom's Hardware](https://www.tomshardware.com/tech-industry/tsmcs-joint-european-venture-esmc-breaks-ground-on-german-fab)) |
| Procédés | 28/22 nm planaire et 16/12 nm FinFET, première fonderie FinFET pure de l'UE. 40 000 plaquettes de 300 mm par mois à pleine capacité. **[Vérifié]** ([TrendForce, 20 novembre 2025](https://www.trendforce.com/news/2025/11/20/news-tsmc-dresden-fab-reportedly-wraps-structural-build-eyes-equipment-move-in-in-2h26/)) |
| Calendrier | Premier coup de pioche en août 2024 ; entrée des équipements au second semestre 2026 ; production visée fin 2027. **[Vérifié]** |
| Ouverture | PDK TSMC sous NDA. **[Vérifié]** |
| Accès pour un petit projet | Non documenté. La production servira d'abord l'automobile et l'industrie des actionnaires. Les navettes TSMC passent par Europractice, mais rien n'indique qu'elles seront gravées à Dresde. **[À vérifier]** |

**Pour le projet [Déduit]** : en 16/12 nm, Microwatt atteindrait 1 à 1,5 GHz, un cœur dans le désordre 2 à 3 GHz. **3 GHz est physiquement possible à ce nœud** (des processeurs commerciaux ont dépassé 4 GHz en 12 nm, comme les Ryzen 2000 d'AMD gravés chez GlobalFoundries **[À vérifier]**), mais avec des équipes de conception physique professionnelles. Pour un projet bénévole, 2 à 2,5 GHz est plus réaliste. La puce 8 cœurs ferait environ 30 à 45 mm².

### 3.4 Autres sites européens

| Site | État | Intérêt pour le projet |
| :-- | :-- | :-- |
| **Intel, Leixlip (Irlande)** | Intel 3, procédé EUV, « le plus avancé fabriqué en Europe » selon Intel ; nouvel investissement de 5 Md€ annoncé en juillet 2026 pour les Xeon. **[Vérifié]** ([TrendForce, 14 juillet 2026](https://www.trendforce.com/news/2026/07/14/news-intel-pours-e5b-into-ireland-fab-doubling-down-on-intel-3-as-europes-most-advanced-chip-node/)) | Seul nœud de pointe en Europe. Accès d'un client extérieur non documenté. **[À vérifier]** |
| **Intel, Magdeburg (Allemagne)** | Projet abandonné. **[Vérifié]** ([Tom's Hardware](https://www.tomshardware.com/tech-industry/intel-commits-5-7-billion-to-ireland-one-year-after-cancelling-its-german-and-polish-fab-projects)) | Aucun |
| **STMicroelectronics, Crolles (France)** | 28 nm FD-SOI disponible en navette chez Europractice (9 000 €/mm²), mais aucune navette en 2026. Le projet d'usine 300 mm commune avec GlobalFoundries est suspendu depuis janvier 2025. **[Vérifié]** ([Europractice](https://europractice-ic.com/schedules-prices-2026/), [eeNews, 21 janvier 2025](https://www.eenewseurope.com/fr/la-fab-st-glofo-prevue-a-crolles-ne-se-fera-pas/)) | Faible pour l'instant. CMP (Grenoble) propose aussi ce procédé. **[À vérifier]** |
| **Ligne pilote FAMES, CEA-Leti (Grenoble)** | Ligne pilote FD-SOI du Chips Act (830 M€), inaugurée le 30 janvier 2026, ouverte aux PME, start-up et laboratoires par appels ouverts (2e appel prévu en 2026). **[Vérifié]** ([Commission européenne](https://digital-strategy.ec.europa.eu/en/news/fames-pilot-line-inaugurated-advance-ultra-low-power-semiconductors-europe)) | Recherche, pas production. Piste de partenariat pour des nœuds FD-SOI futurs (10 nm et moins **[À vérifier]**) |
| **Ligne pilote APECS (Fraunhofer et 9 partenaires)** | Ligne pilote du Chips Act pour l'assemblage avancé et les chiplets, 730 M€ sur 4,5 ans, accès annoncé pour les PME et start-up. Démarrée en décembre 2024. **[Vérifié]** ([Fraunhofer IIS](https://www.iis.fraunhofer.de/en/pr/2024/press_release_start_apecs_pilot_line.html)) | Assemblage européen des chiplets |

---

## 4. La filière taïwanaise (TSMC)

Xavier Bertaux le rappelle : graver à Taïwan ne change ni le RTL, ni l'ISA, ni le firmware, qui restent ouverts et auditables. Le risque est l'**approvisionnement** (blocus, tensions, priorités données aux grands clients), pas l'ouverture.

| Nœud | Navettes (Europractice 2026) | Plaquette (estimation) | Jeu de masques (estimation) | Fréquence Microwatt **[Déduit]** | Fréquence cœur dans le désordre **[Déduit]** | Surface 8 cœurs + caches **[Déduit]** |
| :-- | :-- | :-- | :-- | :-- | :-- | :-- |
| 28 nm HPC+ | 8 navettes ; mini@sic environ 8 500 à 10 600 € pour 1 mm² | ~3 000 $ | ~1 M$ | 0,6 à 1,1 GHz | 1,2 à 1,8 GHz | 45 à 60 mm² |
| 16/12 nm FinFET | 6 navettes ; mini@sic 26 600 à 30 600 € pour 1 mm², puis 2 570 à 2 830 € par 0,1 mm² | ~5 500 $ | ~1,8 M$ | 1 à 1,5 GHz | 2 à 3 GHz | 30 à 45 mm² |
| 7 nm (N7) | 2 navettes, prix sur demande | ~9 500 $ | ~3,5 M$ | 1,3 à 2 GHz | 2,5 à 3,5 GHz (IBM estime 2,4 à 3,9 GHz pour A2O) | 18 à 28 mm² |
| 5 nm (N5/N4) | Pas de navette Europractice listée | ~18 500 $ (faible confiance) | ~6,5 M$ | Sans intérêt pour Microwatt | 3 à 4 GHz | 14 à 22 mm² |
| 3 nm (N3) | Pas de navette Europractice listée | 20 000 à 27 000 $ | ~15 M$ | Sans intérêt pour Microwatt | 3 à 4 GHz et plus, à consommation moindre | 11 à 18 mm² |

Sources **[Vérifié]** : navettes ([Europractice, 2026](https://europractice-ic.com/schedules-prices-2026/)) ; plaquettes et masques ([Silicon Analysts, page mise à jour en 2026, sources de 2024 à 2026, prix de gros volume, majorer de 20 à 40 % pour de petits volumes](https://siliconanalysts.com/data/wafer-pricing)) ; 3 nm et 2 nm ([TrendForce, 8 octobre 2025](https://www.trendforce.com/news/2025/10/08/news-tsmc-2nm-reportedly-up-10-20-far-below-rumored-50-3-7nm-to-rise-single-digit-in-2026/) : 25 000 à 27 000 $ en 3 nm, ~30 000 $ en 2 nm) ; hausses de TSMC jusqu'à 10 % prévues en 2027 ([TrendForce, 22 juillet 2026](https://www.trendforce.com/news/2026/07/22/news-tsmc-reportedly-plans-up-to-10-price-hikes-in-2027-with-extra-hpc-premiums-apple-nvidia-in-focus/)).

Remarques **[Déduit]** :

- Les surfaces ne baissent pas autant que la finesse de gravure : la mémoire cache et surtout les interfaces (DDR, E/S) rétrécissent peu.
- Le coût total d'une puce ne se limite pas aux masques : outils de conception commerciaux, blocs physiques (PHY DDR, PCIe), vérification. Selon [Silicon Analysts (mars 2026)](https://siliconanalysts.com/analysis/fabless-startup-tapeout-cost-guide), le coût complet d'un projet va de 5 à 30 M$ entre 28 et 7 nm, et de 30 à plus de 100 M$ en 5 et 3 nm. **[Vérifié]** (estimation de l'éditeur)
- **En dessous de 7 nm, la puce coûte plus cher à concevoir qu'à fabriquer.** Pour un projet financé par des précommandes, 16/12 nm et 7 nm sont les nœuds taïwanais les plus raisonnables.
- Pour un petit client, TSMC ne travaille pas en direct : il faut passer par Europractice ou un centre de conception agréé (voir l'étude CPU).

---

## 5. Coût d'une puce 8 cœurs selon le volume

Calcul **[Déduit]** : plaquettes de 300 mm, densité de défauts de 0,1 par cm², surfaces du milieu des fourchettes ci-dessus, prix de plaquette et de masques de la section 4. **Fabrication seule** : ni conception, ni boîtier, ni test (compter environ 10 à 30 $ de plus par puce), ni marge.

| Filière | Surface | Puces par plaquette (environ) | Coût par puce : 1 000 ex. | 10 000 ex. | 100 000 ex. |
| :-- | :-- | :-- | :-- | :-- | :-- |
| GF 22FDX, Dresde | 50 mm² | ~1 250 | ~1 500 $ | ~150 $ | ~18 $ |
| TSMC 28 nm, Taïwan | 55 mm² | ~1 150 | ~1 000 $ | ~100 $ | ~13 $ |
| TSMC 16/12 nm, Taïwan ou ESMC | 35 mm² | ~1 850 | ~1 800 $ | ~185 $ | ~21 $ |
| TSMC 7 nm, Taïwan | 22 mm² | ~3 000 | ~3 500 $ | ~350 $ | ~38 $ |
| TSMC 5 nm, Taïwan | 16 mm² | ~4 150 | ~6 500 $ | ~650 $ | ~70 $ |
| TSMC 3 nm, Taïwan | 13 mm² | ~5 150 | ~15 000 $ | ~1 500 $ | ~155 $ |

Lecture : jusqu'à environ 10 000 exemplaires, **ce sont les masques qui font le prix**. Une campagne de précommandes de quelques milliers de cartes finance une puce en 22 ou 28 nm, difficilement une puce en 7 nm, et pas une puce en 3 nm. Avant les masques de production, les **navettes** permettent de valider le silicium pour quelques dizaines à quelques centaines de milliers d'euros.

---

## 6. Compatibilité avec les chiplets

| Standard | Constat | Intérêt |
| :-- | :-- | :-- |
| **Bunch of Wires (BoW)**, Open Compute Project | Spécification de couche physique publiée sous licence ouverte en juillet 2022, pensée pour des nœuds non avancés et des boîtiers organiques simples ; utilisée par au moins 10 entreprises. **[Vérifié]** ([eeNews](https://www.eenewseurope.com/en/open-source-chiplet-interconnect-spec-aims-for-composable-silicon)). Version 2.0d publiée par l'OCP. **[Vérifié]** ([OCP](https://www.opencompute.org/documents/bow-specification-v2-0d-final-pdf/)) | Le plus compatible avec l'ouverture du projet et avec IHP ou 22FDX |
| **UCIe** | Standard dominant de l'industrie (version 2.0 en août 2024). Le consortium n'offre pas de mécanisme centralisé de licence ; des brevets essentiels peuvent demander une licence à des conditions « raisonnables et non discriminatoires ». **[Vérifié]** ([Legal500, 1er août 2025](https://www.legal500.com/intelligence/united-states/intellectual-property/the-chiplet-shift-evolving-interface-standards-and-commercial-ecosystems)). Compatibilité avec CERN-OHL-S (ADR-009) : **[À vérifier]** | Interopérabilité avec l'industrie, mais risque de licence |
| **IHP Open ADK** | Kit d'assemblage 2,5D ouvert, format « .chiplet » libre de droits et sans revendication de brevet, sur interposeur IHP. **[Vérifié]** | Assemblage de démonstrateurs chiplets 100 % ouverts et européens |

**Lien avec le double chemin [Déduit]** : les chiplets permettent de répartir le risque. Le chiplet d'E/S (contrôleur mémoire, Ethernet, PCIe pour les SSD M.2) n'a pas besoin d'un nœud fin et peut rester en Europe (22FDX). Seul le chiplet de cœurs gagne à passer en 7 nm à Taïwan. En cas de blocage, on remplace uniquement le chiplet de cœurs par une version européenne plus lente, avec la même interface BoW, le même boîtier et la même carte. L'assemblage peut se faire en Europe (ligne pilote APECS, IHP).

---

## 7. Le double chemin Europe / Taïwan : ce qu'il coûte

### 7.1 Ce qui est commun (gratuit)

- **RTL, ISA, firmware, logiciel** : identiques. Le même binaire `ppc64le` tourne sur les deux puces. **[Déduit]** Seules différences : fréquences, tensions et réglages d'initialisation de la mémoire (paramètres du firmware, pas un autre firmware).
- **Vérification fonctionnelle** : les bancs de test cocotb / Verilator sont communs.

### 7.2 Ce qui doit être refait pour chaque filière

| Poste | Même procédé TSMC (Taïwan et ESMC) | Fonderie différente (TSMC Taïwan et GF 22FDX Dresde) |
| :-- | :-- | :-- |
| Conception physique (synthèse, placement-routage, timing) | À reprendre peu ou pas, si le PDK est identique **[À vérifier]** | À refaire entièrement : autres cellules, autres mémoires, autres règles |
| Blocs physiques (mémoires, PLL, E/S, PHY DDR) | Les mêmes | À obtenir pour chaque nœud ; souvent sous licence payante, peu d'équivalents ouverts |
| Jeu de masques | Peut-être transférable, sinon un 2e jeu (~1 à 1,8 M$) **[À vérifier]** | Un 2e jeu complet (~1 à 1,5 M$ en 22FDX) |
| Qualification (fiabilité, tests, caractérisation) | À refaire en partie | À refaire en entier |
| Performance du repli | Identique | Plus faible (~1 GHz en 22FDX contre 2,5 à 3,5 GHz en 7 nm) |
| Surcoût estimé **[Déduit]** | Faible : qualification et, au pire, un 2e jeu de masques | Un 2e projet de conception physique : environ 30 à 50 % du coût de conception du premier, plus les masques |

### 7.3 Ce qu'on peut faire dès maintenant, à coût presque nul **[Déduit]**

1. **RTL indépendant de la technologie** : aucune cellule ni mémoire propre à une fonderie dans le RTL, seulement des « enveloppes » (mémoires, horloges, E/S) remplacées par nœud.
2. **Un flot de conception multi-PDK** : IHP SG13G2 (ouvert) comme référence permanente, plus un nœud commercial. OpenROAD et LibreLane gèrent déjà plusieurs PDK.
3. **Interfaces internes au format standard** : BoW pour le lien entre chiplets, interfaces mémoire et bus documentés.
4. **Garder le nœud européen « chaud »** : graver régulièrement une puce de test européenne (IHP, puis 22FDX), même quand la version performante vient de Taïwan, pour que le repli reste réellement disponible.

### 7.4 Point de vigilance pour la mission **[Déduit]**

Un RTL ouvert ne garantit pas, à lui seul, que la puce gravée lui est fidèle : une fonderie, européenne ou non, pourrait en théorie modifier le dessin. Les parades connues sont l'inspection de puces prélevées (imagerie, rétro-ingénierie) et le recoupement entre deux fonderies. Le double chemin aide aussi sur ce point : deux puces issues de deux fonderies, au comportement identique, sont plus difficiles à piéger. Les méthodes et leur coût sont à étudier. **[À vérifier]**

---

## 8. Corrections des estimations données dans la discussion

| Estimation donnée le 5 décembre 2026 | Correction |
| :-- | :-- |
| 130 nm IHP : « quelques centaines de MHz » | **Quelques dizaines de MHz** (40 à 100 MHz) avec les outils et cellules ouverts. Basilisk : 77 à 97 MHz. **[Vérifié pour Basilisk, Déduit pour Microwatt]** |
| 22 nm GF Dresde : « 1 à 2 GHz » | **Environ 1 GHz** pour Microwatt (0,6 à 1,2 GHz) ; 1,7 GHz est un maximum mesuré sur un cœur comparable à tension élevée. **[Déduit à partir d'une mesure vérifiée]** |
| ESMC Dresde : 12-16 nm pour 3 GHz | Procédés confirmés (28/22 et 16/12 nm, production fin 2027). 3 GHz possible avec un cœur dans le désordre et une conception physique de niveau professionnel ; 2 à 2,5 GHz plus réaliste pour le projet. **[Vérifié pour les procédés, Déduit pour la fréquence]** |
| « Aucune usine en Europe sous 7 nm » | Intel 3 est gravé en Irlande, mais pour Intel ; GF prépare un FD-SOI de classe 7 nm à Dresde pour 2028. Pour un client extérieur, il n'existe aujourd'hui aucun nœud européen accessible sous 12 nm. **[Vérifié / À vérifier pour l'accès]** |
| Masques 5/3 nm : « des dizaines de millions » | Masques : ~6,5 M$ en 5 nm, ~15 M$ en 3 nm ; le coût complet du projet, lui, se compte en dizaines de millions. **[Vérifié, estimation de l'éditeur]** |

---

## 9. Feuille de route proposée **[Déduit]**

| Étape | Filière | Contenu | Budget indicatif (décembre 2026) |
| :-- | :-- | :-- | :-- |
| G0 | Aucune | FPGA, RTL portable, flot multi-PDK | Bénévolat |
| G1 | IHP 130 nm, programme gratuit | Blocs de moins de 2 mm² (FPU, cache, lien BoW) | 0 € |
| G2 | IHP 130 nm, navette open source | Microwatt 1 cœur complet, 100 % ouvert et européen, 40 à 100 MHz | 15 000 à 45 000 € |
| G3 | GF 22FDX Dresde, navette | Puce de test 2 cœurs, ~1 GHz | 130 000 à 180 000 € |
| G4 | GF 22FDX Dresde (ou TSMC 28 nm Taïwan), masques dédiés | Puce 8 cœurs ~1 GHz pour les précommandes | 1 à 1,5 M$ de masques, plus la conception |
| G5 | TSMC 7 nm Taïwan, repli ESMC 16/12 nm ou GF FDX Fusion | Chiplet de cœurs dans le désordre, 2,5 à 3,5 GHz | Plusieurs M$ de masques ; projet de plusieurs dizaines de M$ |

---

## 10. Questions ouvertes

- Conditions exactes des navettes open source IHP (surface cumulée de 100 ou 150 mm²) et éligibilité d'une association.
- Accès d'un petit projet à ESMC, et identité réelle des procédés avec ceux de TSMC à Taïwan (PDK, masques transférables).
- Accès d'un client extérieur à Intel 3 en Irlande.
- Lieu de fabrication de GF 12LP+.
- Conditions de licence de UCIe face à CERN-OHL-S ; état de BoW 2.x.
- Blocs physiques ouverts pour 22FDX (mémoires, PLL, PHY DDR) : aucun n'a été identifié dans cette étude.
- Surface et fréquence réelles de Microwatt : à mesurer par une synthèse sur le PDK IHP ouvert, première action concrète et gratuite.

## Sources (consultées le 5 décembre 2026)

- [Europractice, calendrier et tarifs des navettes 2026](https://europractice-ic.com/schedules-prices-2026/)
- [IHP Open PDK (GitHub)](https://www.github.com/IHP-GmbH/IHP-Open-PDK)
- [Hackster : programme de navette gratuite IHP](https://www.hackster.io/news/ihp-offers-open-source-chip-designs-a-shot-at-a-free-130nm-bicmos-production-run-b88d98620be9)
- [Leibniz : IHP Open ADK, conception ouverte de chiplets (juillet 2026)](https://www.leibniz-gemeinschaft.de/en/about-us/whats-new/news/forschungsnachrichten-single/newsdetails/offenes-chiplet-design)
- [Basilisk, ETH Zurich (arXiv 2406.15107, juin 2024)](https://arxiv.org/html/2406.15107v1)
- [Zaruba et Benini, Ariane en 22FDX (arXiv 1904.05442, 2019)](https://arxiv.org/pdf/1904.05442)
- [Unite.AI : extension de GlobalFoundries à Dresde et FDX Fusion (9 octobre 2026)](https://unite.ai/globalfoundries-tops-out-dresden-fab-expansion-and-unveils-fdx-fusion)
- [heise : GlobalFoundries investit 1,1 Md€ à Dresde](https://heise.de/-10434816)
- [TrendForce : ESMC Dresde (20 novembre 2025)](https://www.trendforce.com/news/2025/11/20/news-tsmc-dresden-fab-reportedly-wraps-structural-build-eyes-equipment-move-in-in-2h26/)
- [Tom's Hardware : premier coup de pioche d'ESMC](https://www.tomshardware.com/tech-industry/tsmcs-joint-european-venture-esmc-breaks-ground-on-german-fab)
- [TrendForce : Intel 3 en Irlande (14 juillet 2026)](https://www.trendforce.com/news/2026/07/14/news-intel-pours-e5b-into-ireland-fab-doubling-down-on-intel-3-as-europes-most-advanced-chip-node/)
- [Tom's Hardware : Intel abandonne Magdeburg et investit en Irlande](https://www.tomshardware.com/tech-industry/intel-commits-5-7-billion-to-ireland-one-year-after-cancelling-its-german-and-polish-fab-projects)
- [eeNews : l'usine ST-GlobalFoundries de Crolles suspendue (21 janvier 2025)](https://www.eenewseurope.com/fr/la-fab-st-glofo-prevue-a-crolles-ne-se-fera-pas/)
- [Commission européenne : inauguration de la ligne pilote FAMES (janvier 2026)](https://digital-strategy.ec.europa.eu/en/news/fames-pilot-line-inaugurated-advance-ultra-low-power-semiconductors-europe)
- [Fraunhofer IIS : démarrage de la ligne pilote APECS (décembre 2024)](https://www.iis.fraunhofer.de/en/pr/2024/press_release_start_apecs_pilot_line.html)
- [Silicon Analysts : prix des plaquettes par nœud (2026)](https://siliconanalysts.com/data/wafer-pricing)
- [Silicon Analysts : coût d'une gravure pour une start-up (mars 2026)](https://siliconanalysts.com/analysis/fabless-startup-tapeout-cost-guide)
- [TrendForce : prix TSMC 2 nm et 3 nm (8 octobre 2025)](https://www.trendforce.com/news/2025/10/08/news-tsmc-2nm-reportedly-up-10-20-far-below-rumored-50-3-7nm-to-rise-single-digit-in-2026/)
- [TrendForce : hausses TSMC prévues en 2027 (22 juillet 2026)](https://www.trendforce.com/news/2026/07/22/news-tsmc-reportedly-plans-up-to-10-price-hikes-in-2027-with-extra-hpc-premiums-apple-nvidia-in-focus/)
- [eeNews : spécification BoW (juillet 2022)](https://www.eenewseurope.com/en/open-source-chiplet-interconnect-spec-aims-for-composable-silicon)
- [OCP : spécification BoW 2.0d](https://www.opencompute.org/documents/bow-specification-v2-0d-final-pdf/)
- [Legal500 : standards de chiplets et brevets (août 2025)](https://www.legal500.com/intelligence/united-states/intellectual-property/the-chiplet-shift-evolving-interface-standards-and-commercial-ecosystems)
