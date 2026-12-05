# ADR-010 : GPU basé sur Vortex (cœurs RISC-V) pour le moment

* **Date :** 2026-12-05
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après les échanges du 2026-12-05
* **Discussion :** échanges de conception du 2026-12-05
* **Liens :** Précise ADR-001 (GPU Vortex) et ADR-006 (GPU en puce séparée) ; à lire avec ADR-003, ADR-004 et ADR-009.

## 1. Contexte et problème posé
Le GPU retenu par ADR-001 est Vortex (https://github.com/vortexgpgpu/vortex, licence Apache 2.0). Ses cœurs exécutent le jeu d'instructions **RISC-V** (RV32/RV64), alors que le projet a choisi OpenPOWER pour le CPU (ADR-003) en raison de la dérive de RISC-V vers des extensions fermées ou payantes. Il faut dire si ce choix reste acceptable pour le GPU.

## 2. Options envisagées
* **Option A :** garder Vortex, cœurs RISC-V.
* **Option B :** chercher ou concevoir un GPU ouvert sur une autre base (par exemple OpenPOWER).

## 3. Décision retenue
**Option A, pour le moment.** Le GPU reste basé sur Vortex, parce qu'il s'appuie entièrement sur du libre : rien de fermé.
* **Aucune extension RISC-V propriétaire ou payante** ne sera utilisée dans le GPU.
* Le choix est **réversible** : une nouvelle fiche pourra le remplacer si une meilleure base ouverte apparaît ou si Vortex dérive.

## 4. Alternatives écartées et pourquoi
* **Autre base de GPU :** aucune alternative ouverte et aussi avancée n'est identifiée à ce jour ; en concevoir une retarderait fortement le projet.

## 5. Justification et conséquences
* **Avantages :** base libre existante, avec pile logicielle ouverte (OpenCL, travaux Vulkan / Mesa) ; ADR-006 fait du GPU une puce séparée, son jeu d'instructions interne n'est donc pas visible des logiciels du CPU, qui passent par les pilotes.
* **Compromis / Contraintes :** le projet maintient deux jeux d'instructions (OpenPOWER côté CPU, RISC-V côté GPU) et deux chaînes de compilation. Les brevets OpenPOWER (voir ADR-009) ne couvrent pas le GPU : seule la licence du projet y protège l'ouverture.

## 6. Points incertains / à vérifier
* Vortex ajoute ses propres instructions GPU (gestion des threads et des warps) dans l'espace d'opcodes réservé aux extensions personnalisées de RISC-V. Elles sont **ouvertes** (publiées avec Vortex) mais **non standard** : à confirmer qu'elles ne sont soumises à aucune condition fermée ou payante.
* La combinaison Apache 2.0 (Vortex) + CERN-OHL-S-2.0 reste à confirmer (voir ADR-009).
