# ADR-004 : Rester strictement dans l'ISA OpenPOWER approuvée, sans instruction maison

* **Date :** 2026-12-04
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après les échanges du 2026-12-04
* **Discussion :** échanges de conception du 2026-12-04 ; étude de faisabilité CPU : https://claude.ai/artifact/WeJjJ5wU88MpjQdrsPQVHk
* **Liens :** Complète ADR-001 et ADR-003.

## 1. Contexte et problème posé
La Power ISA prévoit un espace d'opcodes réservé aux extensions personnalisées (dit « sandbox »). Certains projets libres s'en servent pour ajouter leurs propres instructions, par exemple SVP64 de Libre-SOC. Le projet doit dire s'il s'autorise de telles extensions.

## 2. Options envisagées
* **Option A :** ISA approuvée seulement, aucune instruction maison.
* **Option B :** ISA approuvée + extensions maison dans l'espace sandbox (ex. SVP64).

## 3. Décision retenue
**Option A.** Le CPU n'implémente que des instructions de la Power ISA approuvée par l'OpenPOWER Foundation. Aucune instruction maison, aucun usage de l'espace sandbox. SVP64 de Libre-SOC est donc exclu tant qu'il ne fait pas partie de l'ISA approuvée.

## 4. Alternatives écartées et pourquoi
* **Extensions maison / sandbox :** elles reproduiraient exactement la fragmentation reprochée à RISC-V (ADR-003) et casseraient la compatibilité logicielle avec les autres implémentations OpenPOWER.

## 5. Justification et conséquences
* **Avantages :** tout binaire `powerpc64le-linux-gnu` standard reste utilisable ; pas de chaîne de compilation spécifique à maintenir.
* **Compromis / Contraintes :** les besoins d'accélération (audio, graphique) passent par le DSP et le GPU séparés, pas par de nouvelles instructions CPU. Une extension ne pourra être adoptée qu'après son intégration officielle dans la Power ISA, via une nouvelle fiche.

## 6. Points incertains / à vérifier
Le contenu exact du sous-ensemble de conformité visé (Power ISA 3.1 « LCS », avec VSX selon ADR-001) doit être vérifié dans le texte officiel de la Power ISA 3.1 avant de figer le périmètre du cœur.
