# Étude : support graphique et calcul de Vortex (OpenGL, Vulkan, OpenCL, CUDA/HIP)

> **Document d'étude, pas une décision.** Les décisions sont dans [`docs/decisions/`](../decisions/README.md) ; en cas de divergence, les fiches ADR font foi. Cette étude répond au point « état réel à vérifier » d'ADR-016 (API du GPU) et complète ADR-010 (GPU Vortex).
>
> Rédigée le 5 décembre 2026 par Claude (assistant IA), à la demande de Xavier Bertaux (@bertauxx72), pour les ingénieurs bénévoles. *English version: [vortex-graphics-support.md](vortex-graphics-support.md).*

## Résumé

- **OpenGL / OpenGL ES : non.** Le dépôt Vortex actuel ne contient aucun pilote ni test OpenGL. L'article de 2021 annonçait OpenGL, mais ce chemin n'existe plus dans l'arbre.
- **Vulkan : oui, en simulation, partiellement.** Un pilote Mesa nommé **vortexpipe** existe dans un fork de Mesa. Il est testé en intégration continue (79 programmes de test) sur le simulateur SimX, et une partie sur la simulation RTL. Il n'a pas passé la suite de conformité Vulkan (CTS), et ce qu'il ne sait pas faire retombe sur le processeur hôte.
- **OpenCL : oui, version 1.2,** par PoCL, sans double précision (fp64) ni demi-précision (fp16).
- **Matériel graphique : présent en RTL.** Rastériseur, unité de texture, fusion de sortie (profondeur, stencil, mélange) et unité de lancer de rayons, testés en simulation RTL.
- **Pour notre carte (Linux ppc64le), tout reste à faire côté intégration :** toute la pile est construite et testée sur x86_64 uniquement, il n'existe aucun pilote noyau Linux (DRM), aucun contrôleur d'affichage, et le pilote Mesa n'est pas intégré à Mesa officiel.

Réponse à Xavier : Vortex n'est pas compatible OpenGL aujourd'hui. La cible est OpenGL complet (bureau) et Vulkan, pas OpenGL ES. Pour démarrer : **Zink** (OpenGL au-dessus de Vulkan, déjà dans Mesa), une fois le pilote Vulkan solide, avec un seul pilote à maintenir. À terme : un vrai pilote OpenGL 4.6 natif, quand la puce aura évolué (orientation de Xavier). Ceci est une déduction, non testée.

## Périmètre et méthode

- **Source examinée :** fork du projet [`EuroOpenPower/vortex`](https://github.com/EuroOpenPower/vortex), commit `672886f404654667195e55a7cc36a362dd925ff7` (celui figé dans `fusesoc.conf`), `VORTEX_VERSION=3.0`, `TOOLCHAIN_REV=v3.0.4`.
- **Ce qui a été fait :** lecture du code RTL, des sources logicielles, de la documentation de conception (`docs/designs/`) et du catalogue de tests d'intégration continue (`ci/testcases/`).
- **Ce qui n'a pas été fait :** rien n'a été compilé ni exécuté. Le fork de Mesa (`vortexgpgpu/mesa`) n'a pas pu être consulté directement (accès réseau bloqué) ; ce qui le concerne vient de la documentation Vortex.

**Légende des niveaux de preuve :**

- **[V] Vérifié :** constaté dans les fichiers du dépôt (code, tests, catalogue CI).
- **[D] Documenté :** affirmé par la documentation Vortex, non reproduit par nous.
- **[X] Déduit :** notre analyse, à confirmer par des essais.

## Tableau de synthèse

| API / fonction | État dans Vortex | Où c'est testé | Preuve |
| :-- | :-- | :-- | :-- |
| OpenGL / OpenGL ES | Absent | Nulle part | [V] |
| Vulkan (graphisme + calcul) | Pilote vortexpipe dans un fork Mesa, couverture partielle, repli sur CPU | CI : 79 tests sur SimX, quelques-uns en RTL | [V] tests, [D] pilote |
| Vulkan ray query (`VK_KHR_ray_query`) | Partiel, avec repli CPU pour la construction des structures | CI SimX et RTL (`raytrace`) | [V] tests, [D] limites |
| Vulkan ray tracing pipeline | Non | — | [D] |
| OpenCL | 1.2 profil complet, par PoCL ; pas de fp64/fp16 | CI : 47 tests ; CTS OpenCL lancé sur SimX | [V] tests, [D] CTS |
| HIP (AMD) | Par chipStar → SPIR-V → PoCL | CI : 4 tests | [V] |
| CUDA | Par CuPBoP (traduction) | CI nocturne, script | [V] |
| Calcul tensoriel | Unité TCU (WGMMA, parcimonie 2:4) | RTL + tests | [V] |

## 1. Matériel graphique (RTL)

Vérifié dans `hw/rtl/` [V] :

- **`raster/`** : rastériseur (équations d'arêtes, tuiles, early-Z, lancement des fragments vers les cœurs).
- **`tex/`** : unité de texture (adressage, 7 formats, filtrage bilinéaire, trilinéaire, bordure).
- **`om/`** : fusion de sortie (*output merger*, l'équivalent des ROP) : profondeur, stencil, mélange, opérations logiques, plusieurs cibles de rendu (MRT).
- **`rtu/`** : unité de lancer de rayons (parcours de BVH, intersections boîte et triangle).
- **`tcu/`** : cœurs tensoriels ; **`cp/`** : processeur de commandes ; **`vm/`** : mémoire virtuelle (MMU).
- **`VX_graphics.sv`** regroupe rastériseur et fusion de sortie ; texture et lancer de rayons sont dans chaque *socket*.

Points importants pour les ingénieurs :

- Les unités fixes calculent **en virgule fixe**, pas en flottant (classe « mobile ») [D]. Ce que ces unités ne savent pas faire passe par un repli logiciel exécuté sur les cœurs du GPU lui-même, pas sur l'hôte [D].
- La doc indique que le chemin critique pour l'accélération sur FPGA (Alveo U55C) est la **validation du timing à 300 MHz**, pas encore faite [D].
- **Aucun contrôleur d'affichage** (balayage vidéo, sortie DisplayPort) n'existe dans Vortex [V : aucune occurrence]. Notre `docs/memory-map.md` prévoit déjà un client « balayage vidéo » prioritaire sur la VRAM : c'est un bloc à concevoir séparément.
- Vortex expose une interface mémoire **AXI** (`hw/rtl/Vortex_axi.sv`) [V], alors que `docs/memory-map.md` place la VRAM sur **TileLink**. Un pont AXI vers TileLink sera nécessaire [X].

## 2. Vulkan : le pilote vortexpipe

**Ce qui existe :**

- **vortexpipe** est un pilote Gallium dans le fork [`vortexgpgpu/mesa`](https://github.com/vortexgpgpu/mesa), branche `vortex_3.1`, basé sur Mesa `25.1.0` [D] (`docs/building_toolchain.md`).
- Il fonctionne **au-dessus de llvmpipe** (le moteur de rendu logiciel de Mesa) et passe par **lavapipe** (l'interface Vulkan logicielle de Mesa). Il remplace seulement les fonctions qu'il sait accélérer et renvoie tout le reste à llvmpipe, donc au **CPU hôte** [D] (`docs/designs/vortexpipe_architecture.md` §1.1, §1.5).
- Les shaders sont compilés sur l'hôte : NIR → LLVM IR → binaire RISC-V `.vxbin` [D].
- **Tests [V] :** 79 programmes dans `tests/vulkan/` (triangle, profondeur, stencil, mélange, MSAA, MRT, textures 1D/3D/cube, ombres, instanciation, requêtes de rayons, etc.). Le catalogue `ci/testcases/vulkan.yaml` lance toute la suite sur **SimX** et sur le pilote **xrt**, et quelques cas (`raytrace`, `multidraw`) en **simulation RTL**.
- **Mode strict [V] :** les tests sont lancés avec `MESA_VORTEX_STRICT=1` par défaut (`tests/vulkan/common.mk`), ce qui interdit le repli silencieux sur le CPU. Un test qui passe a donc vraiment tourné sur Vortex. Exception : les tests de requêtes de rayons utilisent `STRICT=0`.

**Ce qui manque [D] :**

- **Pas de CTS Vulkan sur le matériel** (`graphics_hardware_stack.md` §7). La version annoncée est celle de lavapipe (1.4), l'objectif réel est Vulkan 1.3 + lancer de rayons.
- **Écarts connus de conformité**, acceptés sans erreur mais avec un résultat faux : filtrage anisotrope ignoré, *mirror-clamp* ramené à *clamp*, alpha test, *depth bounds* et *alpha-to-coverage* ignorés, certains facteurs de mélange ramenés à ONE, *depth clamp* ignoré ; pas de bande de garde (*guardband*) ; débordements silencieux au-delà de 65 535 pixels de large ou 2^20 primitives par appel (§1.5.1, §3).
- **Repli sur CPU** pour les lignes et points, le MSAA 2x/8x, certaines variables non perspectives, et la construction des structures d'accélération de lancer de rayons (§1.5.1, ray tracing §11).
- **Pas de pipeline de lancer de rayons** (`traceRays`, récursion) ; seules les *ray queries* existent.
- **Traçabilité :** la doc indique que la version précompilée v3.0.4 de Mesa vient d'un commit (`d6393456d15`) **pas encore publié** sur le dépôt public. Pour notre exigence d'auditabilité, il faudra un commit public et reconstructible [D, à vérifier].

## 3. OpenGL et OpenGL ES

- **Aucun pilote, aucun test, aucune documentation OpenGL** dans le dépôt [V] (recherche dans `docs/`, `sw/`, `tests/`, `ci/`). Le Mesa de Vortex est construit avec `vulkan-drivers=swrast` (lavapipe) ; rien ne documente l'usage de vortexpipe derrière l'interface OpenGL de Mesa [D].
- L'article MICRO 2021 de Vortex annonçait « OpenCL et OpenGL » : cette affirmation concerne une ancienne version et ne correspond plus à l'arbre actuel.
- **Deux voies possibles [X] :**
  1. **Zink** : le pilote OpenGL de Mesa qui fonctionne au-dessus de n'importe quel pilote Vulkan. C'est la voie la moins coûteuse, mais elle dépend de la qualité du pilote Vulkan.
  2. **Brancher vortexpipe sur l'interface OpenGL de Mesa** : vortexpipe étant un pilote Gallium, c'est théoriquement possible, mais rien n'est construit ni testé.
- **Cible du projet :** OpenGL **complet** (OpenGL de bureau, version 4.x) et Vulkan. OpenGL ES n'est pas une cible prioritaire (préférence de Xavier Bertaux, 2026-12-05) : il sert surtout aux téléphones et aux GPU intégrés ARM. Zink fournit d'ailleurs OpenGL ES en plus, sans travail supplémentaire [X].
- **Orientation de Xavier Bertaux (2026-12-05) :** **Zink pour démarrer**, puis, à terme, un **vrai pilote OpenGL 4.6 natif** quand la puce GPU aura évolué. Zink donne OpenGL rapidement avec un seul pilote (Vulkan) ; le pilote natif viendra quand le matériel justifiera ce second chantier.
- Le niveau d'OpenGL atteint par Zink dépend des fonctions Vulkan que le pilote fournit [X].

## 4. OpenCL, HIP et CUDA

- **OpenCL [D] :** PoCL, profil complet OpenCL 1.2 (`docs/designs/opencl_on_vortex.md` §6). Entiers 64 bits oui ; **fp64 et fp16 non annoncés** ; images en logiciel (lecture 2D pouvant passer par l'unité de texture). Le CTS OpenCL est lancé par catégorie sur SimX. Limite connue : l'échantillonnage d'images 3D plante le compilateur. **Pas d'OpenCL 3.0.**
- **Tests [V] :** 47 programmes dans `tests/opencl/` (Rodinia, sgemm, etc.).
- **HIP [V/D] :** chipStar → SPIR-V → PoCL → Vortex ; 4 tests (`tests/hip/`).
- **CUDA [V] :** intégration CuPBoP lancée chaque nuit par script (`ci/testcases/integration/cupbop.yaml`). Licence et couverture de CuPBoP non vérifiées (point ouvert d'ADR-016).

## 5. Ce qui manque pour notre carte (Linux ppc64le)

Ces points ne concernent pas Vortex en lui-même, mais son intégration dans notre carte.

1. **Hôte ppc64le absent [V].** Toute la chaîne est documentée et précompilée pour x86_64 (Ubuntu 22.04, RHEL 9) ; le fichier ICD s'appelle `lvp_icd.x86_64.json`. Il faudra construire pour `powerpc64le-linux-gnu` : LLVM (cibles PowerPC et RISC-V), Mesa avec vortexpipe, PoCL, chipStar et le runtime Vortex.
2. **Compilation des shaders et repli sur l'hôte [X].** Les shaders sont compilés par LLVM sur le CPU, et tout ce qui n'est pas accéléré tourne dans llvmpipe sur le CPU. Avec Microwatt (dans l'ordre, sans VMX/VSX, environ 100 MHz sur FPGA), ce repli sera très lent. Objectif : zéro repli en usage normal (mode strict), et un cache des shaders compilés.
3. **Pas de pilote noyau Linux [V].** Les backends du runtime (`sw/runtime/` : simx, rtlsim, opae, xrt, aved, firesim, gem5, foldsim) sont soit des simulateurs, soit des cartes FPGA PCIe pilotées par les outils des fabricants (OPAE d'Intel, XRT d'AMD/Xilinx). Il faudra :
   - un **pilote DRM** pour Linux (GPL-2.0, intégré au noyau, dans l'esprit d'ADR-015) : allocation de la VRAM, mémoire virtuelle et IOMMU, file de commandes, synchronisation ;
   - un **nouveau backend du runtime** (`libvortex-<nom>.so`) qui parle à ce pilote.
4. **Pas d'affichage [V].** Il faut un contrôleur d'affichage (balayage de la VRAM, DisplayPort) et son pilote KMS. Aujourd'hui, la présentation à l'écran passe par le CPU.
5. **Mesa officiel [X].** vortexpipe est dans un fork et modifie à la volée les tables de fonctions de llvmpipe. Ce n'est probablement pas acceptable tel quel dans Mesa officiel. À terme, un **pilote Vulkan natif** dans Mesa est la voie durable, mais c'est un très gros chantier.
6. **Conformité.** Il faudra lancer les CTS Vulkan et OpenCL sur notre matériel. Se déclarer conforme auprès du Khronos Group demande une adhésion payante (voir ADR-016).
7. **Version de Mesa [D].** Le fork est basé sur Mesa 25.1.0 et devra suivre les versions officielles.

## 6. Chantiers proposés pour les bénévoles

Par ordre logique ; aucun n'est encore décidé.

| # | Chantier | Compétences | Dépend de |
| :-- | :-- | :-- | :-- |
| G1 | Reproduire la CI Vortex (SimX) sur x86_64 : Vulkan, OpenCL, tests graphiques ; publier les résultats | Linux, Make, CI | — |
| G2 | Construire LLVM, Mesa/vortexpipe, PoCL et le runtime Vortex pour `powerpc64le-linux-gnu`, et faire tourner SimX sur un hôte ppc64le (QEMU ou machine POWER) | Chaînes de compilation, Mesa | G1 |
| G3 | Obtenir un commit public et reconstructible du fork Mesa ; le forker dans EuroOpenPower et le figer | Git, Mesa | — |
| G4 | Lancer le CTS Vulkan et le CTS OpenCL sur SimX ; publier la liste des échecs | Vulkan, OpenCL | G1 |
| G5 | Corriger les écarts de conformité (*silent collapse*), puis réduire les replis sur CPU | Mesa, NIR, LLVM | G4 |
| G6 | Essayer Zink au-dessus de lavapipe + vortexpipe pour OpenGL complet (bureau) ; mesurer la version atteinte et ce qui marche | Mesa, OpenGL | G1 |
| G7 | Spécifier le pilote DRM Linux de Vortex et le backend runtime associé | Noyau Linux, DRM | Interface puce (G9) |
| G8 | Concevoir le contrôleur d'affichage (balayage VRAM, DisplayPort) et son pilote KMS | RTL, DisplayPort, DRM/KMS | memory-map |
| G9 | Pont AXI (Vortex) vers TileLink (VRAM) et lien CPU–GPU ; tests cocotb/Verilator | RTL, vérification | memory-map |
| G10 | À terme : pilote OpenGL 4.6 natif dans Mesa (Gallium), quand la puce GPU aura évolué (orientation de Xavier Bertaux) | Mesa, OpenGL, compilateurs | G5, G6, puce GPU évoluée |

## 7. Points incertains

- Le contenu exact du fork Mesa (`vortexgpgpu/mesa`, branche `vortex_3.1`) n'a pas été lu directement ; tout ce qui le concerne vient de la documentation Vortex.
- Le nombre de tests Vulkan qui passent réellement aujourd'hui n'est pas connu : seule la présence dans le catalogue CI est vérifiée, pas les résultats des dernières exécutions.
- Le cas `isa-4` du catalogue Vulkan vise le pilote `xrt` ; s'il s'agit d'une carte réelle ou d'un émulateur n'est pas vérifié.
- La performance de Mesa/llvmpipe sur Microwatt n'est pas mesurée ; l'estimation « très lent » est une déduction.
- La faisabilité d'un pilote OpenGL par Zink sur ce pilote Vulkan n'est pas testée.
