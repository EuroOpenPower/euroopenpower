# ADR-013 : Fork de Microwatt dans l'organisation, intégré comme dépendance FuseSoC

* **Date :** 2026-12-05
* **Statut :** Proposé
* **Demandé par :** Xavier Bertaux (@bertauxx72), fondateur du projet (fork + sous-module Git)
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux
* **Liens :** applique ADR-012 (Microwatt base du CPU) ; licences selon ADR-009.

## 1. Contexte et problème posé
ADR-012 fait de Microwatt la base du CPU. Xavier Bertaux a créé le 2026-12-05 un fork dans l'organisation : https://github.com/EuroOpenPower/microwatt (branche `master`). Il a demandé que ce fork soit relié au dépôt principal par un sous-module Git.

**Obstacle technique :** le dépôt principal utilise le format d'objets **SHA-256** de Git, alors que Microwatt utilise **SHA-1**. Git (version 2.43 testée) refuse d'enregistrer un sous-module SHA-1 dans un dépôt SHA-256 (« does not have a commit checked out », puis refus de l'entrée `160000` dont l'empreinte n'a pas la bonne longueur). Un sous-module n'est donc pas possible tant que les deux dépôts n'ont pas le même format.

## 2. Options envisagées
* **Option A :** dépendance **FuseSoC** : le fichier `fusesoc.conf`, déjà utilisé par le projet, déclare le fork comme bibliothèque Git, figée sur un commit précis.
* **Option B :** copie des sources de Microwatt dans `rtl/cpu_openpower/microwatt/`, avec le commit d'origine noté dans un fichier.
* **Option C :** recréer le dépôt principal en SHA-1 pour pouvoir utiliser un sous-module.

## 3. Décision proposée
**Option A.** Bloc ajouté à `fusesoc.conf` :
```ini
[library.microwatt]
location = fusesoc_libraries/microwatt
sync-uri = https://github.com/EuroOpenPower/microwatt.git
sync-type = git
sync-version = f341bed306a9a7281bf65200df8cc1f0a002617d
auto-sync = true
```
La commande `fusesoc library update` récupère le fork au commit indiqué dans `fusesoc_libraries/microwatt/` (dossier ignoré par Git). Pour suivre une nouvelle version, on change `sync-version` dans une PR, ce qui laisse une trace écrite. Le cœur s'appelle alors `::microwatt:0` dans FuseSoC.

## 4. Alternatives écartées et pourquoi
* **Option B (copie) :** elle alourdit le dépôt et coupe le lien avec l'historique de Microwatt. Les modifications deviennent difficiles à renvoyer au projet d'origine.
* **Option C (repasser en SHA-1) :** elle impose de réécrire tout l'historique et toutes les PR déjà fusionnées. Elle abandonne aussi SHA-256, plus robuste que SHA-1 face aux collisions.

## 5. Justification et conséquences
* **Avantages :** même effet qu'un sous-module : un dépôt séparé, une version figée et une mise à jour tracée. FuseSoC est déjà l'outil de construction du projet et Microwatt fournit déjà son fichier `microwatt.core`.
* **Contraintes :** `git clone --recursive` ne suffit pas, il faut lancer `fusesoc library update` (FuseSoC ≥ 2.0, testé avec 2.4.7). Les modifications de Microwatt se font dans le fork `EuroOpenPower/microwatt`, puis le commit est mis à jour ici.
* **Licence :** les fichiers du fork gardent leur licence CC-BY 4.0 et leur mention « © IBM Corp. 2019 » (voir `NOTICE.md`).

## 6. Points incertains / à vérifier
* Si l'interopérabilité SHA-1/SHA-256 de Git progresse, un vrai sous-module pourra être réexaminé.
* Le choix initial de SHA-256 pour le dépôt principal n'est consigné dans aucune fiche ; à confirmer par Xavier Bertaux.
