# Projet de statuts de l'association EuroOpenPower (loi 1901)

> **PROJET – pas un avis juridique.** Ce texte est une proposition de travail rédigée par Claude (assistant IA) à la demande de Xavier Bertaux, fondateur du projet, le 2026-12-05 (chantier 18, issue [#40](https://github.com/EuroOpenPower/euroopenpower/issues/40)). Il doit être relu par un juriste avant tout dépôt : voir la liste des points à vérifier dans la [fiche pratique](fiche-pratique-creation.md#7-points-à-faire-relire-par-un-juriste).
>
> **La version française fait foi.** La [version anglaise](association-statutes-en.md) est une traduction informative pour les contributeurs.
>
> Les passages entre crochets `[…]` sont à compléter ou à choisir au moment de la création.

---

## Préambule

Les dirigeants européens revendiquent l'indépendance numérique, mais une grande partie des infrastructures dites « souveraines » reposent sur des machines, des puces et des micrologiciels conçus hors de l'Union européenne, que personne ne peut auditer. Les membres fondateurs créent la présente association pour concevoir, en commun et en open hardware intégral, un ordinateur dont chaque élément, du processeur au logiciel, puisse être lu, vérifié, fabriqué et réparé par quiconque.

L'association s'inspire de l'esprit des machines à coprocesseurs spécialisés (processeur central, processeur graphique, processeur de signal audio), mais avec du matériel moderne. Il ne s'agit pas d'un projet de rétro-informatique : cet héritage est architectural.

Les décisions techniques prises avant la création de l'association sont consignées dans le registre public du projet (`docs/decisions/` du dépôt [EuroOpenPower/euroopenpower](https://github.com/EuroOpenPower/euroopenpower)). L'association les reprend à son compte à sa création.

---

## Titre I – Constitution, objet, siège, durée

### Article 1 – Constitution et dénomination

Il est fondé entre les adhérents aux présents statuts une association régie par la loi du 1er juillet 1901 et le décret du 16 août 1901, ayant pour titre : **EuroOpenPower** [nom à confirmer après vérification de sa disponibilité, voir la fiche pratique].

### Article 2 – Objet

L'association a pour objet :

1. de concevoir, documenter, prototyper et promouvoir du matériel informatique entièrement ouvert (*open hardware*) : processeur central conforme à l'architecture OpenPOWER (Power ISA), processeur graphique, processeur de signal audio, carte mère et logiciels associés ;
2. de contribuer à une souveraineté numérique européenne réelle, du matériel jusqu'au logiciel, en rendant ces conceptions librement auditables, fabricables et modifiables ;
3. de fédérer des contributeurs bénévoles, de toute origine, autour de ces travaux, et de conserver une trace publique de toutes les décisions prises ;
4. de faciliter la fabrication et la diffusion de cartes et de puces issues de ces conceptions, par elle-même ou par tout fabricant respectant les principes fondateurs.

### Article 3 – Principes fondateurs

Les principes suivants s'imposent à tous les organes de l'association, à ses membres et à ses partenaires, **sans limite de durée**. Ils constituent le cahier des charges fondamental du projet. Ils ne peuvent être que **renforcés**, jamais affaiblis, dans les conditions de l'article 18.

Les choix techniques détaillés (cœur de processeur retenu, finesse de gravure, interfaces) restent, eux, révisables par le comité technique d'architecture selon l'article 17, à condition de respecter ces principes : un projet sur plusieurs décennies doit pouvoir suivre l'évolution des technologies sans trahir ses principes.

1. **Ouverture totale.** Les conceptions matérielles sont publiées sous licence fortement réciproque (CERN-OHL-S-2.0) et les micrologiciels sous licence GNU GPL version 3 ou ultérieure, selon la décision ADR-009 du registre. Aucune conception de l'association ne peut être placée sous une licence moins ouverte ou propriétaire.
2. **Aucun code fermé, aucune porte dérobée.** Aucun micrologiciel fermé, aucun bloc de propriété intellectuelle fermé et aucune porte dérobée ne sont admis dans les conceptions de l'association. Tout micrologiciel doit pouvoir être audité, modifié et réinstallé par l'utilisateur.
3. **Respect strict des normes ouvertes.** Le processeur central respecte l'architecture OpenPOWER approuvée, sans instruction ajoutée par l'association.
4. **Gratuité pour les fabricants.** L'association n'exige aucune redevance, certification payante ou licence payante des fabricants qui utilisent ses conceptions.
5. **Transparence des décisions.** Toute décision technique ou institutionnelle est consignée par écrit, avec son auteur et sa date, dans un registre public.
6. **Indépendance.** Aucun financement, aucun partenariat et aucune contribution, d'où qu'ils viennent, ne donnent de droit sur la ligne du projet ni sur les décisions prises (article 13).
7. **Ouverture à tous.** Les contributions venant de toute personne, quelle que soit sa nationalité ou son lieu de résidence, sont bienvenues, dans le respect des principes ci-dessus.

### Article 4 – Moyens d'action

Pour réaliser son objet, l'association peut notamment :

* tenir un dépôt public des conceptions, études et décisions ;
* réaliser des études, des prototypes, des cartes de validation sur circuits logiques programmables (FPGA) et des puces gravées ;
* organiser des **pré-commandes** de cartes FPGA puis de puces ou cartes gravées, et vendre ces produits, à titre accessoire et dans le respect de sa gestion désintéressée ;
* déposer et gérer une marque collective ou de conformité, utilisable gratuitement dans les conditions de l'article 23 ;
* organiser des rencontres, formations et publications ;
* nouer des partenariats avec des organismes de recherche, des associations, des fondations ou des entreprises, dans le respect de l'article 13 ;
* et plus généralement tout moyen légal conforme à son objet.

### Article 5 – Siège social

Le siège social est fixé à : [adresse]. Il peut être transféré en France par simple décision du bureau, ratifiée par la prochaine assemblée générale.

### Article 6 – Durée

La durée de l'association est illimitée.

---

## Titre II – Membres

### Article 7 – Composition

L'association se compose de :

* **membres fondateurs** : les personnes physiques signataires des présents statuts ; ils ont les mêmes droits que les membres actifs ;
* **membres actifs** : les personnes physiques qui contribuent aux travaux de l'association (conception, rédaction, traduction, vérification, organisation) et sont à jour de leur éventuelle cotisation ;
* **membres bienfaiteurs** : les personnes physiques ou morales qui soutiennent financièrement l'association. Ce titre est honorifique : il ne donne **aucun droit de vote**, sauf si la personne est par ailleurs membre actif, et alors avec une seule voix ;
* **membres partenaires** : les personnes morales (associations, universités, entreprises, collectivités) qui participent aux travaux. Ils ont voix consultative et ne votent pas.

Chaque membre ayant le droit de vote dispose d'**une seule voix**, quel que soit le montant de ses contributions financières.

### Article 8 – Admission

L'adhésion est ouverte à toute personne qui accepte les présents statuts, les principes fondateurs et le règlement intérieur, **sans distinction de nationalité ni de lieu de résidence**.

Les demandes d'adhésion sont agréées par le bureau. Un refus est motivé par écrit et ne peut se fonder que sur une contradiction avec les principes fondateurs ou sur un comportement contraire au règlement intérieur. Le demandeur peut faire appel devant la prochaine assemblée générale.

### Article 9 – Cotisation

La cotisation est **gratuite ou symbolique**. Son montant éventuel est fixé chaque année par l'assemblée générale ordinaire. Aucun membre n'est tenu à un autre engagement financier.

### Article 10 – Perte de la qualité de membre

La qualité de membre se perd par :

* la démission, adressée par écrit (courrier électronique compris) au bureau ;
* le décès de la personne physique ou la dissolution de la personne morale ;
* le non-paiement de la cotisation, lorsqu'elle existe, après rappel resté sans effet pendant trois mois ;
* la radiation prononcée par le bureau pour motif grave, notamment l'introduction volontaire de code fermé ou d'une porte dérobée, ou une violation des principes fondateurs, après que l'intéressé a été invité à fournir ses explications. L'intéressé peut faire appel devant l'assemblée générale.

### Article 11 – Responsabilité des membres

Le patrimoine de l'association répond seul des engagements contractés en son nom. Aucun membre, fondateur ou dirigeant ne peut en être tenu personnellement responsable, sous réserve des règles légales sur la responsabilité des dirigeants en cas de faute de gestion.

---

## Titre III – Ressources, indépendance et pré-commandes

### Article 12 – Ressources

Les ressources de l'association comprennent :

* les cotisations éventuelles ;
* les dons manuels et le mécénat ;
* les subventions publiques, européennes ou privées ;
* le produit des pré-commandes et des ventes de cartes, de puces et de produits liés à son objet ;
* les recettes de manifestations et de publications ;
* toute autre ressource autorisée par la loi.

### Article 13 – Indépendance à l'égard des financeurs

1. **Aucun don, mécénat, parrainage, subvention, partenariat ou autre contribution financière ou matérielle, quel qu'en soit le montant et quelle qu'en soit l'origine, ne permet de modifier la ligne du projet, les principes fondateurs, le cahier des charges ou les résolutions et décisions déjà prises par l'association.**
2. Une contribution financière ne donne droit à **aucun siège**, **aucun droit de vote**, **aucun droit de veto**, **aucune priorité** dans les décisions et aucun droit particulier sur les conceptions de l'association.
3. L'association **refuse** toute contribution assortie de conditions contraires aux principes fondateurs, ou qui viserait à orienter les décisions techniques. Une contribution acceptée par erreur dans ces conditions est restituée.
4. Toute convention de mécénat, de parrainage, de subvention ou de partenariat rappelle expressément le présent article.
5. L'association publie chaque année la liste de ses financeurs personnes morales et des dons de personnes physiques dépassant [montant à fixer par le règlement intérieur], sauf demande d'anonymat d'une personne physique pour un don qui ne crée aucun lien avec les décisions.

### Article 14 – Pré-commandes

Les sommes reçues au titre des pré-commandes sont comptabilisées séparément et affectées aux produits commandés. Les conditions de pré-commande (délais, remboursement en cas d'abandon d'une série, remise accordée aux testeurs de la carte FPGA lors de la commande d'une version gravée) sont fixées par des conditions générales adoptées par le bureau et publiées avant toute ouverture des pré-commandes. Une pré-commande ne donne aucun droit sur les décisions de l'association.

---

## Titre IV – Fonctionnement

### Article 15 – Assemblée générale ordinaire

L'assemblée générale ordinaire comprend tous les membres ayant le droit de vote ; les membres bienfaiteurs et partenaires peuvent y assister avec voix consultative. Elle se réunit au moins une fois par an, sur convocation du bureau envoyée au moins quinze jours à l'avance par courrier électronique, avec l'ordre du jour.

Compte tenu du caractère international des contributeurs, l'assemblée peut se tenir **à distance** (visioconférence) ou de façon mixte, et les votes peuvent avoir lieu par voie électronique, selon les modalités du règlement intérieur, qui garantissent l'identification des votants et le secret du vote lorsqu'il est demandé.

L'assemblée entend le rapport moral et le rapport financier, approuve les comptes, fixe la cotisation éventuelle, élit le bureau et le comité technique d'architecture, et délibère sur les questions inscrites à l'ordre du jour. Les décisions sont prises à la majorité des suffrages exprimés. Un membre peut donner procuration à un autre membre, chacun ne pouvant détenir plus de [deux] procurations.

### Article 16 – Bureau

L'association est administrée par un bureau d'au moins deux personnes, élues pour [trois] ans par l'assemblée générale parmi les membres ayant le droit de vote. Les membres sortants sont rééligibles.

*[Choisir une des deux formules au moment de la création :]*

* **Formule A (minimale, conseillée au départ) :** le bureau comprend un président ou une présidente et un trésorier ou une trésorière ; un secrétaire peut être ajouté quand l'association grandit. Le président ou la présidente représente l'association ; le trésorier ou la trésorière tient les comptes et suit les pré-commandes.
* **Formule B (collégiale) :** le bureau est un collège d'au moins deux co-administrateurs, sans président. Il répartit entre ses membres, par une décision écrite publiée, la représentation de l'association, la tenue des comptes et le secrétariat ; il désigne celui ou celle qui représente l'association en justice.

Le bureau gère l'association au quotidien, prépare le budget et les assemblées, et représente l'association en justice et dans tous les actes de la vie civile, par la personne désignée selon la formule retenue. Le bureau n'a **aucun pouvoir sur le contenu technique** des conceptions, qui relève du comité technique d'architecture.

Les premiers membres du bureau sont désignés par l'assemblée constitutive.

### Article 17 – Comité technique d'architecture (CTA)

1. Le CTA décide des choix techniques (fiches de décision du registre, cahier des charges, acceptation des contributions majeures). Il est lié par les principes fondateurs : toute décision qui leur serait contraire est nulle.
2. Il comprend de [trois] à [neuf] membres, élus pour [deux] ans par l'assemblée générale parmi les membres actifs, sur la base de leurs contributions techniques publiques. Jusqu'à sa première élection, ses attributions sont exercées par le fondateur du projet, comme le prévoit le registre des décisions.
3. **Déclaration d'intérêts.** Chaque membre du CTA déclare publiquement ses liens avec tout financeur de l'association, avec tout fabricant de semi-conducteurs ou de matériel informatique, et toute obligation légale, contractuelle ou professionnelle qui pourrait le contraindre à introduire une fonction cachée ou à transmettre des informations confidentielles du projet. Il s'abstient sur les décisions concernées.
4. Toute décision du CTA est publiée dans le registre public avec son motif, les noms des votants et la date.
5. Un recours contre une décision du CTA peut être porté devant l'assemblée générale, qui ne peut l'annuler que si elle est contraire aux principes fondateurs ou aux statuts.

> *Note : décidé par Xavier Bertaux le 2026-12-05, aucun siège n'est réservé selon la nationalité ou la résidence. Les ingénieurs de tout pays sont bienvenus ; le cahier des charges est protégé par les règles (articles 3, 13, 17 et 18).*

### Article 18 – Assemblée générale extraordinaire et modification des statuts

L'assemblée générale extraordinaire est convoquée par le bureau ou à la demande d'au moins un quart des membres ayant le droit de vote. Elle seule peut modifier les statuts, décider la dissolution ou une fusion.

* Les modifications des statuts sont adoptées à la majorité des **deux tiers** des suffrages exprimés, la moitié au moins des membres ayant le droit de vote étant présents, représentés ou ayant voté à distance. Faute de quorum, une seconde assemblée est convoquée et délibère sans condition de quorum.
* **Clause de verrouillage.** Les **articles 3, 13, 22, 24 et le présent alinéa** (principes fondateurs, indépendance, licences, dévolution, verrouillage) sont intangibles quant à leur sens. Ils ne peuvent être modifiés que pour **renforcer** l'ouverture, la transparence ou l'indépendance du projet, ou pour une rectification de forme qui n'en change pas la portée. Aucune modification ne peut avoir pour effet de rendre une conception de l'association moins ouverte, d'autoriser du code fermé ou une porte dérobée, de soumettre les fabricants à une redevance, ou de donner un droit de décision à un financeur.
* Même dans ces limites, une modification de ces articles exige : l'**unanimité des membres ayant le droit de vote** (et non des seuls présents), lors de **deux assemblées générales extraordinaires successives séparées d'au moins douze mois**, après un avis écrit du comité technique d'architecture publié dans le registre des décisions.
* La proposition de modification doit en outre être approuvée, **avant chaque** assemblée, par une délibération écrite et nominative du **bureau, à l'unanimité de ses membres en fonction** (en formule B, de tous les co-administrateurs en fonction), publiée dans le registre des décisions. Pour que ce vote ne puisse jamais être bloqué par une vacance, il porte sur les seuls membres en fonction le jour de la délibération ; si le bureau compte alors moins de deux membres, il doit d'abord être complété par l'assemblée générale.
* Une délibération contraire à ce verrouillage est réputée **contraire à l'objet de l'association**. Tout membre peut en demander l'annulation en justice.

> *Note : par principe, les statuts ne dépendent d'aucune personne : aucun accord individuel (fondateur compris) n'est requis (décision de Xavier Bertaux, 2026-12-05). Le verrouillage repose uniquement sur des règles.*
>
> *Limite juridique (voir la fiche pratique, section 8) : en droit français, une association est un contrat entre ses membres ; une interdiction absolue et perpétuelle de modifier les statuts n'est pas garantie devant un juge, et les membres peuvent toujours dissoudre l'association. Le verrou le plus solide est ailleurs : les licences copyleft et l'absence de cession de droits (article 22).*

### Article 19 – Registre des décisions

Les décisions de l'assemblée générale, du bureau et du CTA sont consignées par écrit, avec leur date et le nom de leurs auteurs. Les décisions techniques et les décisions qui touchent aux principes fondateurs sont publiées dans le dépôt public du projet. Les procès-verbaux d'assemblée sont signés par le président ou la présidente et un autre membre du bureau.

### Article 20 – Bénévolat et frais

Les fonctions de membre du bureau et du CTA sont bénévoles. Seuls les frais engagés pour l'association, sur justificatifs et avec l'accord préalable du trésorier, peuvent être remboursés. Aucun bénéfice ni aucune part de l'actif ne peut être distribué aux membres.

### Article 21 – Règlement intérieur

Un règlement intérieur, adopté par l'assemblée générale, précise les présents statuts : modalités de vote à distance, adhésion, processus de décision technique, déclaration d'intérêts, publication des financements. Il ne peut contredire les statuts.

---

## Titre V – Propriété intellectuelle et marque

### Article 22 – Licences et contributions

Les conceptions de l'association sont publiées sous les licences définies par le registre des décisions (ADR-009), sans possibilité de les placer sous une licence moins ouverte. Les contributeurs conservent leurs droits d'auteur et certifient l'origine de leurs contributions selon le *Developer Certificate of Origin* (DCO) en vigueur dans le dépôt. L'association n'exige et n'accepte **aucune cession de droits** : elle ne détient donc pas, et ne pourra jamais détenir seule, le pouvoir de changer la licence des conceptions publiées. Ce qui a été publié sous licence ouverte le reste.

### Article 23 – Marque

L'association peut déposer une marque destinée à identifier les produits conformes à ses conceptions et à ses principes. Son usage est **gratuit**, sur simple **déclaration de conformité** publiée par le fabricant. Le bureau, sur avis du CTA, peut retirer ce droit d'usage à un fabricant dont les produits ne respectent pas les principes fondateurs (notamment l'ajout de code fermé ou d'une porte dérobée), après l'avoir invité à se mettre en conformité. Les conditions sont précisées dans une politique de marque publiée.

---

## Titre VI – Dissolution et transfert

### Article 24 – Dissolution

La dissolution est prononcée par l'assemblée générale extraordinaire à la majorité des deux tiers des suffrages exprimés. Elle désigne un ou plusieurs liquidateurs.

L'actif net éventuel est attribué à un ou plusieurs organismes à but non lucratif poursuivant un objet similaire (matériel ou logiciel libre et ouvert), désignés par l'assemblée, et dont les statuts reprennent les principes fondateurs de l'article 3. Il ne peut en aucun cas être attribué aux membres. Les conceptions restent publiées sous leurs licences ouvertes. La marque est transférée à l'organisme bénéficiaire, à charge pour lui de respecter l'article 23, ou à défaut abandonnée.

Les pré-commandes non honorées sont remboursées en priorité sur l'actif, avant toute attribution.

### Article 25 – Transfert vers une association de droit suisse

Si le développement du projet le justifie, l'assemblée générale extraordinaire peut décider, à la majorité des deux tiers, de poursuivre l'activité au sein d'une association de droit suisse (articles 60 et suivants du Code civil suisse) dont les statuts reprennent l'objet, les principes fondateurs et les articles 13, 22 et 23 des présents statuts. L'opération se fait par dissolution de la présente association et attribution de son actif à cette association, ou par tout autre moyen légal qu'un conseil juridique validera.

### Article 26 – Formalités

Le président ou la présidente, ou toute personne mandatée, accomplit les formalités de déclaration et de publication prévues par la loi, notamment la déclaration des modifications des statuts et des changements de dirigeants dans les trois mois.

---

Fait à [ville], le [date], en [nombre] exemplaires originaux.

| Nom, prénom | Fonction | Signature |
| :-- | :-- | :-- |
| [Xavier Bertaux] | [Président] | |
| [Nom] | [Trésorier, ou co-administrateur en formule B] | |
