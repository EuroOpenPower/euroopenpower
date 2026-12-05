# ADR-009 : Licences – CERN-OHL-S-2.0 pour le matériel, GPL v3 pour les firmwares

* **Date :** 2026-12-05
* **Statut :** Proposé
* **Décidé par :** pas encore décidé ; orientation proposée par Stephane (@bertauxx72). L'exclusion de la CERN-OHL-P, elle, est décidée par Stephane (2026-12-05).
* **Rédigé par :** Claude (assistant IA), à la demande de Stephane, d'après les échanges du 2026-12-05
* **Discussion :** à compléter avec le lien de la pull request qui acceptera cette fiche
* **Liens :** Sert la mission décrite dans l'index (aucun ajout de code fermé) ; complète ADR-008.

## 1. Contexte et problème posé
Le dépôt contient aujourd'hui des licences incohérentes : `LICENSE` est la GPL v3 ; `NOTICE.md` et `CONTRIBUTING.md` annoncent CERN-OHL-S-2.0 pour le matériel, sans que son texte soit présent ; `README.md` (anglais) parle de CERN-OHL-P v2 pour les schémas. Le projet veut que tout fabricant puisse produire des puces ou des cartes à partir de ses designs, à condition de ne rien y ajouter de fermé.

## 2. Options envisagées
* **Option A :** CERN-OHL-S-2.0 (fortement réciproque) pour le matériel + GPL v3 pour les firmwares.
* **Option B :** CERN-OHL-W-2.0 (faiblement réciproque) pour le matériel.
* **Option C :** CERN-OHL-P-2.0 (permissive) pour le matériel.

## 3. Décision proposée
**Option A.**
* **Matériel** (RTL des puces CPU, GPU, DSP, schémas et routage des cartes) : **CERN-OHL-S-2.0**.
* **Firmwares** (code embarqué dans le CPU, le GPU, le DSP, le BMC, chargeurs d'amorçage) et outils : **GPL-3.0-or-later**.
* **Pilotes :** sous la licence imposée par le projet amont (voir points incertains).

## 4. Alternatives écartées et pourquoi
* **CERN-OHL-P (permissive) : exclue fermement par Stephane le 2026-12-05.** Elle permettrait des versions dérivées fermées et reproduirait les mêmes problèmes que RISC-V (dérive vers des extensions et forks fermés, voir ADR-003).
* **CERN-OHL-W (faiblement réciproque) :** elle permet à un fabricant de combiner le design avec des blocs fermés, ce que la mission du projet veut empêcher.

## 5. Justification et conséquences
* **Avantages :** toute puce ou carte dérivée doit publier ses sources de conception ; la GPL v3 interdit en plus le verrouillage du firmware (« tivoïsation »), donc l'utilisateur garde le droit de le remplacer.
* **Compromis / Contraintes :** certains industriels éviteront une licence fortement réciproque. Une fois la fiche acceptée, il faudra harmoniser `LICENSE`, `NOTICE.md`, `README.md` et `CONTRIBUTING.md`, et ajouter le texte de la CERN-OHL-S-2.0 au dépôt.

## 6. Points incertains / à vérifier
1. **« Available Components » :** la CERN-OHL-S-2.0 prévoit une exception pour les composants disponibles sur le marché (« Available Component »). Elle permet d'utiliser des composants fermés dans un design, à condition qu'ils soient disponibles et documentés. Elle **n'interdit donc pas totalement** le propriétaire. Il faut définir ce que le projet acceptera (par exemple le PHY Ethernet d'ADR-007) et s'il faut une règle supplémentaire, par exemple dans la politique de marque de `NOTICE.md`.
   * **Risque résiduel (identifié avec Stephane le 2026-12-05) :** cette exception pourrait permettre à un fabricant d'intégrer un bloc IP fermé, acheté sur le marché, dans une puce dérivée, tout en respectant la licence. La portée exacte de l'exception pour un bloc IP dans une puce reste à confirmer juridiquement.
   * **Parade proposée (à décider) :** l'usage de la marque du projet est **gratuit**, sur simple auto-déclaration publique de conformité au cahier des charges (sur le modèle de la certification OSHWA, gratuite à notre connaissance, à vérifier). Le cahier des charges porte sur le design des puces CPU, GPU, DSP et de la carte mère. L'association, détentrice de la marque, peut retirer ce droit en cas de violation. Une liste explicite des composants fermés tolérés sur la carte (PHY Ethernet, DRAM…) complète le cahier des charges, tout le reste étant exclu.
   * **Écartée par Stephane (2026-12-05) : une certification payante pour les constructeurs.** Même à faible coût, elle reviendrait à faire payer une licence, ce que le projet veut éviter.
2. **Pilotes Linux :** le noyau Linux est sous GPL-2.0-only. Un pilote intégré au noyau ne peut donc pas être sous GPL v3 seule ; il faudra GPL-2.0-only ou GPL-2.0-or-later, voire une double licence. Les pilotes Mesa restent sous MIT (comme le prévoit déjà `CONTRIBUTING.md`).
3. **Brevets de l'ISA OpenPOWER (point soulevé par Stephane, vérifié le 2026-12-05) :** le CPU dérive des cœurs IBM A2I/A2O. Leurs dépôts sont sous **licence Apache 2.0** (pour A2O, une version modifiée qui étend la licence de brevets aux puces physiques et renvoie à l'EULA de la Power ISA pour les droits propres à l'ISA). L'EULA de la Power ISA de l'OpenPOWER Foundation accorde, gratuitement, une licence de brevets pour fabriquer et vendre des puces, **uniquement si elles sont conformes** (« Power Compliant ») à un sous-ensemble de conformité de l'ISA. Quiconque fabriquerait notre CPU n'aurait donc les droits de brevets qu'en respectant la conformité ISA.
   * **Nuance :** cela garantit la **conformité**, pas l'**ouverture**. Une puce conforme peut rester fermée (comme les processeurs POWER commerciaux d'IBM), et l'EULA autorise des extensions personnalisées que le projet s'interdit (ADR-004). D'où une double protection : brevets OpenPOWER pour la conformité, CERN-OHL-S-2.0 pour l'ouverture.
   * **Ne couvre pas le GPU ni le DSP :** Vortex est sous Apache 2.0 et ses cœurs exécutent le jeu d'instructions **RISC-V** (RV32/RV64) ; l'EULA OpenPOWER ne s'y applique pas. Le DSP n'a pas encore de base choisie. Pour ces deux puces, seule la licence du projet protège l'ouverture.
   * À relire dans la version officielle actuelle de l'EULA (la version consultée est le projet final publié en 2020) : https://openpower.foundation/blog/final-draft-of-the-power-isa-eula-released/
4. **Combinaison Apache 2.0 + CERN-OHL-S-2.0** annoncée dans `NOTICE.md` pour A2O et Vortex : à confirmer juridiquement.
5. **Avis juridique** conseillé avant d'accepter la fiche.
