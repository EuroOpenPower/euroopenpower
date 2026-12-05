# ADR-008 : Priorité à l'ouverture totale plutôt qu'à la performance, sans contrainte de temps

* **Date :** 2026-12-04
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après les échanges du 2026-12-04
* **Discussion :** échanges de conception du 2026-12-04

## 1. Contexte et problème posé
Certains choix opposent une solution plus performante mais partiellement fermée à une solution entièrement ouverte mais moins performante (exemple : Wi-Fi 7 du commerce, dont le firmware est fermé, contre Wi-Fi à firmware libre plus ancien).

## 2. Options envisagées
* **Option A :** privilégier la performance et accepter quelques composants fermés.
* **Option B :** privilégier l'ouverture totale, quitte à perdre en performance ou en délai.

## 3. Décision retenue
**Option B.** En cas de conflit, l'ouverture totale l'emporte sur la performance. Le projet n'a pas de contrainte de calendrier : il est mené sur le long terme par des ingénieurs bénévoles, en évitant les coûts de R&D.

## 4. Alternatives écartées et pourquoi
* **Performance d'abord :** contredirait l'objectif d'une carte 100 % open hardware, qui est la raison d'être du projet.

## 5. Justification et conséquences
* **Avantages :** ligne directrice simple pour trancher les futurs arbitrages ; cohérente avec la règle « zéro blob » de `CONTRIBUTING.md`.
* **Compromis / Contraintes :** les objectifs chiffrés (3 GHz, Wi-Fi 7, etc.) restent des cibles, pas des exigences : un composant fermé ne sera pas accepté pour les atteindre. Pour le Wi-Fi, les pistes à firmware libre seront étudiées en priorité.

## 6. Points incertains / à vérifier
Aucun.
