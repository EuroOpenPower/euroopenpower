# ADR-018 : La mission première du GPU est d'être un GPU 3D fiable pour les utilisateurs

* **Date :** 2026-12-05
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après son message du 2026-12-05
* **Liens :** complète ADR-010 (GPU Vortex) et ADR-016 (API ouvertes) ; s'applique au sujet ouvert « GPU pour l'IA en datacenter » de l'index ; cohérent avec la mission du projet (index du registre).

## 1. Contexte et problème posé
Le sujet ouvert « GPU pour l'IA en datacenter » envisage, à terme, une déclinaison du GPU pour l'IA. Or les grands fabricants (NVIDIA et d'autres) se tournent presque exclusivement vers l'IA, plus rentable, et délaissent les utilisateurs de cartes graphiques. Xavier Bertaux ne veut pas que le GPU du projet suive le même chemin.

## 2. Options envisagées
* **Option A :** laisser les priorités du GPU évoluer selon la demande, IA comprise.
* **Option B :** inscrire que la mission première du GPU est le rendu 3D fiable pour les utilisateurs, et qu'une déclinaison IA ne doit jamais l'en détourner.

## 3. Décision retenue
**Option B.**
* La **mission première** du GPU du projet est d'être un **GPU 3D fiable pour les utilisateurs** (affichage, rendu 3D, OpenGL et Vulkan, selon ADR-016).
* Une éventuelle déclinaison pour l'IA ou les datacenters est **secondaire**. Elle ne doit jamais détourner le GPU de cette mission : pas de suppression ni d'affaiblissement des fonctions graphiques au profit de l'IA, pas de priorité donnée à l'IA dans la feuille de route du GPU grand public.
* Si une version IA voit le jour, elle sera une **déclinaison séparée** (puce ou configuration dédiée), sans retirer de moyens au GPU 3D.

## 4. Alternatives écartées et pourquoi
* **Option A :** c'est exactement l'évolution reprochée à NVIDIA et aux autres fabricants. Elle va contre la mission du projet, qui veut garantir aux utilisateurs un GPU ouvert et durable.

## 5. Justification et conséquences
* **Avantages :** une orientation claire pour les contributeurs et les fabricants ; une protection écrite contre la dérive observée sur le marché.
* **Contraintes :** les choix d'architecture du GPU (unités, mémoire, pilotes) se jugent d'abord sur le rendu 3D. Les blocs utiles à l'IA (unités matricielles, par exemple) restent possibles, s'ils ne pénalisent pas le graphisme.

## 6. Points incertains / à vérifier
* La frontière entre « bloc utile aux deux usages » et « bloc qui détourne le GPU » se jugera au cas par cas, dans de nouvelles fiches.
