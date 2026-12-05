# ADR-014 : Pas de multitude de ports d'extension, plateforme matérielle fixe

* **Date :** 2026-12-05
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après son message du 2026-12-05
* **Liens :** cohérent avec ADR-008 (ouverture avant performance) et ADR-011 (aucun contrôleur à firmware fermé, exception pour les disques) ; ADR-002 (carte mère + SOM) reste valable.

## 1. Contexte et problème posé
Les PC actuels offrent de nombreux ports d'extension (emplacements PCIe, M.2 polyvalents, connecteurs propriétaires). Chacun permet d'ajouter une carte que le système doit ensuite reconnaître et piloter. Xavier Bertaux veut éviter cette multitude de ports, dans l'esprit de Steve Jobs : plus il y a de ports d'extension, plus la diversité des cartes à prendre en charge par le système augmente.

## 2. Options envisagées
* **Option A :** carte ouverte à l'extension, avec plusieurs emplacements PCIe et M.2 polyvalents.
* **Option B :** plateforme matérielle fixe et entièrement connue, avec le moins de ports d'extension possible.

## 3. Décision retenue
**Option B.**
* Pas d'emplacement d'extension généraliste (pas de slot PCIe pour cartes du commerce). Les fonctions de la carte (GPU, DSP, audio, réseau, E/S) sont soudées et connues à l'avance.
* **Ce que vise la règle :** les ports d'extension PCI/PCIe, généralement nombreux sur les cartes mères de PC.
* **Hors de cette règle (précisé par Xavier Bertaux le 2026-12-05) :** les ports USB, DisplayPort et Ethernet, ainsi que le Wi-Fi en M.2. Les emplacements M.2 pour SSD NVMe restent admis (ADR-011).
* Le connecteur du SOM (ADR-002) n'est pas un port d'extension : il reçoit le module CPU du projet lui-même (FPGA puis ASIC), pas une carte tierce.

## 4. Alternatives écartées et pourquoi
* **Option A :** chaque carte tierce ajoute des pilotes à écrire, tester et maintenir, sur une architecture (`ppc64le`) où beaucoup de fabricants ne fournissent rien. Les cartes d'extension embarquent aussi souvent un firmware fermé, ce qu'ADR-011 interdit.

## 5. Justification et conséquences
* **Avantages :** une plateforme fixe et entièrement connue ; un nombre de pilotes limité, plus facile à auditer (aucune porte dérobée, cohérent avec la mission de souveraineté) ; un système plus stable ; moins de cas à tester ; un circuit imprimé plus simple et moins cher.
* **Contraintes :** l'utilisateur ne peut pas ajouter une carte du commerce (carte son, réseau 10 Gbit/s, accélérateur). Les nouveaux besoins passent par une nouvelle révision de la carte ou du SOM, décidée dans une nouvelle fiche.
* **À mettre à jour :** l'étude `docs/studies/architecture-carte.md` mentionne un « slot d'extension » PCIe pour les périphériques du commerce  ; il est écarté par cette fiche (étude corrigée avec cette fiche).

## 6. Points incertains / à vérifier
* Le choix du Wi-Fi lui-même (module M.2 ou puce à firmware libre soudée) reste soumis à ADR-011 et fait l'objet d'un sujet ouvert ; cette fiche ne l'interdit pas.
