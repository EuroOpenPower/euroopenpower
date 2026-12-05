# ADR-016 : API du GPU : normes ouvertes OpenCL et Vulkan, CUDA en compatibilité optionnelle

* **Date :** 2026-12-05
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après les échanges du 2026-12-05
* **Liens :** complète ADR-010 (GPU Vortex) ; licences selon ADR-009 (Mesa en MIT) ; cohérent avec ADR-008 (ouverture avant performance) et ADR-015 (pilotes intégrés au noyau Linux).

## 1. Contexte et problème posé
La documentation de Vortex fait référence à CUDA : comme modèle de programmation pour ses API, et dans ses références (guides NVIDIA, articles de recherche). CUDA est le langage de calcul sur GPU le plus utilisé, mais NVIDIA en contrôle seul la définition, et ses outils (compilateur `nvcc`, bibliothèques) sont fermés. Il faut choisir les API que le GPU du projet prend en charge en priorité.

## 2. Options envisagées
* **Option A :** viser CUDA comme API principale, pour profiter des logiciels existants.
* **Option B :** viser les normes ouvertes du Khronos Group, **OpenCL** (calcul) et **Vulkan** (graphisme et calcul), et ne proposer CUDA qu'en compatibilité optionnelle.

## 3. Décision retenue
**Option B.**
* **API principales :** **OpenCL** et **Vulkan**, normes ouvertes publiées par le Khronos Group. Vortex les prend déjà en charge : OpenCL 1.2 par PoCL, Vulkan par Mesa (d'après sa documentation, état réel à vérifier).
* **CUDA :** compatibilité **optionnelle** seulement, par traduction avec des outils libres (par exemple CuPBoP, qui convertit le code CUDA). Aucun outil NVIDIA fermé n'est utilisé, et le projet ne dépend jamais de CUDA.
* **HIP (AMD) :** même statut que CUDA, s'il est utilisé (Vortex le prend en charge par chipStar, qui passe par OpenCL ou SPIR-V).

## 4. Alternatives écartées et pourquoi
* **Option A :** NVIDIA contrôle seul le langage et peut le modifier ou en restreindre l'usage. Ses outils sont fermés, ce qui est contraire à `CLAUDE.md` (zéro blob propriétaire) et à ADR-011. Le projet dépendrait d'un acteur hors UE, ce qui est contraire à la mission de souveraineté.

## 5. Justification et conséquences
* **Avantages :** des normes ouvertes et documentées, que tout le monde peut implémenter ; des piles logicielles libres déjà intégrées aux distributions Linux (Mesa, PoCL) ; une indépendance vis-à-vis de NVIDIA.
* **Contraintes :** certains logiciels n'existent qu'en CUDA. Ils passeront par une traduction optionnelle, avec des performances et une couverture incertaines.
* **Conformité :** pour se déclarer conforme à OpenCL ou Vulkan et utiliser leurs logos, il faut passer les tests de conformité du Khronos Group, avec une adhésion payante. Le projet peut implémenter ces normes sans cette certification.

## 6. Points incertains / à vérifier
* **État réel dans Vortex :** OpenCL 1.2 seulement (pas OpenCL 3.0) ; Vulkan passe par le pilote Mesa « vortexpipe », dans un fork de Mesa, avec une couverture partielle testée en simulation. Détail dans l'étude [`support-graphique-vortex.md`](../studies/support-graphique-vortex.md) ; essais sur matériel à faire.
* **CuPBoP :** licence, maturité et adaptation à Vortex à vérifier avant tout usage.
* **Certification Khronos :** coût et conditions à vérifier ; à rapprocher du refus des certifications payantes (index du registre, ADR-009).
