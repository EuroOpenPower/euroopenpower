# ADR-015 : Tout composant fermé toléré doit avoir un pilote intégré au noyau Linux

* **Date :** 2026-12-05
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après son message du 2026-12-05
* **Liens :** complète ADR-011 (aucun contrôleur à firmware fermé, exception pour les disques), dont il rend obligatoire le confinement IOMMU proposé, et ADR-014 (ports d'extension ; Wi-Fi en M.2 hors règle) ; cible logicielle `powerpc64le-linux-gnu` (`CLAUDE.md`).

## 1. Contexte et problème posé
Le projet vise la compatibilité avec les distributions Linux standard : un utilisateur doit pouvoir installer une distribution courante sans pilote ajouté à la main. Certains composants fermés restent tolérés : les SSD (exception d'ADR-011) et, éventuellement, un module Wi-Fi en M.2 (hors de la règle d'ADR-014). Un composant dont le pilote vit hors du noyau casse cette compatibilité : il faut le recompiler à chaque mise à jour du noyau, et il est souvent abandonné ou non disponible pour `ppc64le`.

## 2. Options envisagées
* **Option A :** accepter tout composant toléré, quel que soit l'état de son pilote (pilote du fabricant, hors arbre, binaire).
* **Option B :** n'accepter un composant fermé toléré que si son pilote est intégré au noyau Linux officiel (*mainline*).

## 3. Décision retenue
**Option B.**
* Tout composant fermé toléré sur la carte ou dans ses connecteurs (SSD NVMe, module Wi-Fi M.2, etc.) doit être pris en charge par un **pilote intégré au noyau Linux officiel** (arbre principal de kernel.org).
* Aucun pilote **hors arbre** (module DKMS, pilote du fabricant à installer à part) ni **pilote binaire** n'est accepté.
* Le pilote doit fonctionner sur **`ppc64le`**, la cible du projet, et pas seulement sur x86 ou ARM.
* **Firmware chargé par le pilote** (accepté par Xavier Bertaux le 2026-12-05) : s'il est fermé, il doit être **redistribuable et présent dans le dépôt `linux-firmware`**, pour que les distributions le fournissent sans manipulation.
* **Condition :** tout composant à firmware fermé est **confiné par l'IOMMU**, qui bloque ses accès mémoire non autorisés (DMA limité aux zones que le système lui attribue).
* **Préférence pour le libre :** si un firmware libre existe au moment de la sortie de la carte (par exemple issu de rétro-ingénierie), il est préféré au firmware fermé.

## 4. Alternatives écartées et pourquoi
* **Option A :** elle casse la compatibilité avec les distributions, crée une dépendance au bon vouloir du fabricant et ajoute du code non relu par la communauté du noyau.

## 5. Justification et conséquences
* **Avantages :** les distributions standard fonctionnent sans manipulation ; le pilote est relu, maintenu et suivi par la communauté du noyau ; il reste disponible même si le fabricant abandonne le produit.
* **Contraintes :** la liste des modules utilisables se réduit. Les SSD NVMe ne posent pas de problème : ils utilisent tous le pilote standard `nvme` du noyau. Pour le Wi-Fi M.2, il faudra choisir parmi les puces ayant un pilote intégré (par exemple la famille `mt76` de MediaTek ou `ath12k` de Qualcomm, à vérifier modèle par modèle) et tester leur fonctionnement sur `ppc64le`.

## 6. Points incertains / à vérifier
* **IOMMU :** le confinement exige une IOMMU côté CPU ; sa conception dans le SoC n'est pas encore faite (voir aussi l'exception SSD d'ADR-011).
* **Fonctionnement réel sur `ppc64le` :** un pilote intégré au noyau peut compiler sur `ppc64le` sans avoir jamais été testé sur cette architecture (problèmes possibles d'ordre des octets ou de DMA). Chaque composant retenu devra être testé, par exemple sur une machine Talos II ou Blackbird.
