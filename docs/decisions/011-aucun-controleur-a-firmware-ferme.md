# ADR-011 : Aucun contrôleur à ROM ou firmware fermé sur la carte

* **Date :** 2026-12-05
* **Statut :** Accepté
* **Décidé par :** Stephane (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Stephane, d'après les échanges du 2026-12-05
* **Discussion :** échanges de conception du 2026-12-05
* **Liens :** Applique ADR-008 ; complète ADR-007 (Ethernet) et la liste des composants fermés tolérés proposée dans ADR-009 ; cohérent avec ADR-010 (RISC-V ouvert accepté hors CPU).

## 1. Contexte et problème posé
Beaucoup de cartes mères utilisent des contrôleurs ou microcontrôleurs du commerce (gestion des E/S, de l'alimentation, contrôleur de carte BMC, etc.) dont la ROM ou le firmware est fermé : on ne sait pas réellement ce qu'ils exécutent. C'est contraire à la mission du projet (aucune porte dérobée, voir l'index).

## 2. Options envisagées
* **Option A :** accepter des microcontrôleurs du commerce à firmware fermé pour les fonctions annexes.
* **Option B :** interdire tout contrôleur à ROM ou firmware fermé ; réaliser ces fonctions avec un cœur ouvert et un firmware libre.

## 3. Décision retenue
**Option B.**
* Aucun contrôleur ni microcontrôleur à ROM ou firmware fermé sur la carte.
* Seuls sont tolérés les composants **sans firmware** (par exemple PHY, DRAM), selon la liste explicite proposée dans ADR-009.
* Les fonctions de contrôle (E/S, gestion de carte, etc.) passent par un **cœur ouvert embarqué**, par exemple RISC-V (comme accepté pour le GPU dans ADR-010) ou OpenPOWER, exécutant un **firmware libre** (GPL v3 selon ADR-009).

## 4. Alternatives écartées et pourquoi
* **Microcontrôleurs du commerce à firmware fermé :** impossibles à auditer ; une porte dérobée ou un défaut caché y resterait invisible.

## 5. Justification et conséquences
* **Avantages :** tout le code exécuté sur la carte est auditable.
* **Compromis / Contraintes :** plus de travail de conception (cœur et firmware à intégrer et maintenir). Certains choix existants sont à revoir à la lumière de cette règle (voir ci-dessous).

## 6. Points incertains / à vérifier
* **Cœur de contrôle :** non choisi. VexRiscv ou un petit cœur OpenPOWER comme Microwatt sont des candidats possibles, à comparer.
* **ROM cachées :** beaucoup de puces contiennent une ROM de démarrage ou une configuration interne non documentée, même quand le firmware principal est libre. Exemple : les puces Wi-Fi Atheros étudiées (AR9271, AR7010) ont un firmware libre (open-ath9k-htc), mais il faut vérifier si elles contiennent aussi une ROM interne fermée. Chaque composant de la liste tolérée devra être vérifié sur ce point.
* **Autres composants à examiner :** circuits de gestion d'alimentation (PMIC, configuration interne), contrôleurs de stockage (SSD/NVMe, qui ont toujours un firmware), contrôleurs USB, puces Bluetooth.
