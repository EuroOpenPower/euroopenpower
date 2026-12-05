# ADR-017 : DSP audio basé sur PULP (RISC-V avec extensions Xpulp ouvertes)

* **Date :** 2026-12-05
* **Statut :** Accepté
* **Décidé par :** Xavier Bertaux (@bertauxx72), fondateur du projet
* **Rédigé par :** Claude (assistant IA), à la demande de Xavier Bertaux, d'après les échanges du 2026-12-05
* **Liens :** précise ADR-006 (DSP en puce séparée avec mémoire dédiée) ; cohérent avec ADR-010 (RISC-V ouvert accepté hors du CPU principal), ADR-003 et ADR-004 (qui ne visent que le CPU principal), ADR-009 (licences) et ADR-011.

## 1. Contexte et problème posé
Le projet veut un DSP audio dédié, dans l'esprit du DSP56001 de l'Atari Falcon : un coprocesseur spécialisé, avec sa propre mémoire, relié à la sortie son et au GPU. L'étude carte recommandait un cœur **compatible DSP56300 écrit en salle blanche** (*clean-room*). Or il n'existe aucun cœur matériel ouvert compatible DSP56000/56300 : on ne trouve que des émulateurs logiciels. Ce cœur serait donc à concevoir entièrement.

## 2. Options envisagées
* **Option A :** cœur compatible DSP56300 écrit en salle blanche.
* **Option B :** baser le DSP sur **PULP** (*Parallel Ultra-Low Power*, ETH Zurich et université de Bologne) : cœurs RISC-V de la famille CV32E40P (RI5CY) avec les extensions DSP ouvertes **Xpulp**, regroupés en grappe multi-cœurs.
* **Option C :** traiter l'audio sur le GPU Vortex, sans puce DSP.

## 3. Décision retenue
**Option B.**
* Le DSP audio reprend la plateforme PULP : cœurs CV32E40P avec extensions Xpulp (boucles matérielles, chargements avec post-incrément, multiplication-accumulation, SIMD 8 et 16 bits, manipulation de bits), et grappe multi-cœurs avec mémoire partagée si la charge l'exige.
* « Ne pas réinventer la roue » (Xavier Bertaux) : on réutilise une base ouverte, éprouvée et déjà gravée en silicium, au lieu d'écrire un DSP de zéro.
* **Précision de Xavier Bertaux :** sa réserve sur RISC-V (ADR-003) vise RISC-V comme **plateforme du processeur principal**, et ses extensions fermées et payantes. Elle ne vise pas des extensions ouvertes et libres comme Xpulp, publiées sous licence libre.
* L'héritage DSP56001 et Falcon est **architectural**, pas logiciel : un coprocesseur dédié à l'audio, avec sa mémoire et un lien direct vers le GPU. La compatibilité avec le code assembleur DSP56k n'est pas visée.

**Mise en œuvre (2026-12-05) :** Xavier Bertaux a créé le fork https://github.com/EuroOpenPower/pulpissimo. Il est déclaré dans `fusesoc.conf` (ADR-013), figé sur le commit `bfc3d9a1ef72443464509a22d948f0a6f5b65b4c`. Les quelque 40 blocs dont PULPissimo dépend (dont le cœur CV32E40P) sont récupérés par l'outil **Bender**, aux commits figés dans son `Bender.lock` (voir `rtl/dsp_audio/README.fr.md`).

## 4. Alternatives écartées et pourquoi
* **Option A :** tout le cœur, ses outils (assembleur, compilateur, débogueur) et sa vérification seraient à écrire. Les points juridiques (nom, documentation Motorola/NXP) restent à éclaircir. Le seul gain serait de réutiliser du vieux code DSP56k, ce qui n'est pas un objectif.
* **Option C :** la latence audio deviendrait moins prévisible, et l'audio dépendrait de la charge graphique. Cela va contre l'idée d'un coprocesseur audio dédié.

## 5. Justification et conséquences
* **Avantages :** une base ouverte sous licence Solderpad 0.51 (dérivée d'Apache 2.0), maintenue par l'ETH Zurich et l'OpenHW Group, déjà gravée en silicium ; des outils libres (GCC et LLVM, avec prise en charge des extensions CORE-V) ; une FPU ouverte disponible (FPnew, déjà présente dans Vortex).
* **Contraintes :** le DSP utilise une autre ISA que le CPU (RISC-V et non OpenPOWER), donc une chaîne de compilation de plus à maintenir, comme pour le GPU (ADR-010). Le DSP exécute un firmware libre (GPL v3, ADR-009).
* **À mettre à jour :** l'étude carte (FR et EN), qui recommandait un cœur DSP56300 ; les README, qui annonçaient un cœur Microwatt dans le DSP ; le tableau des tâches de l'appel à contributeurs (tâche 16) — fait avec cette fiche.

## 6. Points incertains / à vérifier
* **Prise en charge des extensions Xpulp / CORE-V dans GCC et LLVM officiels :** une partie est intégrée aux versions récentes, le reste dans les chaînes CORE-V de l'OpenHW Group ; à vérifier extension par extension.
* **Choix précis :** cœur CV32E40P seul, plateforme PULPissimo (un cœur) ou grappe PULP (plusieurs cœurs, mémoire partagée), selon la charge audio visée (5.1, effets, latence). À dimensionner.
* **Licences exactes** des dépôts PULP retenus (Solderpad 0.51 pour le matériel, Apache 2.0 pour une partie du logiciel), à inventorier comme pour Vortex.
