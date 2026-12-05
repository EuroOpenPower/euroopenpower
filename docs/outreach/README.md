# Communication et recrutement / Outreach

**FR.** Ce dossier contient les textes de l'appel à contributeurs bénévoles, prêts à copier-coller, et un mode d'emploi pour les publier. Les textes sont des propositions : seul Xavier Bertaux (ou une personne désignée par Xavier) les publie, et personne ne publie au nom du projet sans l'accord de Xavier.

**EN.** This folder holds the texts of the call for volunteer contributors, ready to copy and paste, and a guide for posting them. The texts are proposals: only Xavier Bertaux (or someone Xavier designates) posts them, and nobody posts on the project's behalf without Xavier's agreement.

| Document | FR | EN |
| :-- | :-- | :-- |
| Appel à contributeurs / Call for contributors | [appel-contributeurs.md](appel-contributeurs.md) | [call-for-contributors.md](call-for-contributors.md) |

---

## Mode d'emploi (FR)

### Ordre de publication conseillé

1. **Préparer l'accueil avant de publier.** Fait le 2026-12-05 : chaque « bon premier chantier » a son *issue* bilingue (#23 à #40, étiquette `good first issue` plus une étiquette de domaine), et un modèle « Proposer un chantier » est dans `.github/ISSUE_TEMPLATE/`. Activer GitHub Discussions (Settings → General → Features) serait utile pour les questions ; sinon les *issues* suffisent. Le salon Matrix/Discord décrit dans [`docs/community/launch-kit.md`](../community/launch-kit.md) n'existe pas encore : ne pas le citer avant de l'avoir créé.
2. **Communautés techniques proches d'abord** (OpenPOWER, Microwatt/LiteX/FuseSoC, Mesa) : ce sont elles qui peuvent critiquer les choix avant une exposition large.
3. **Puis le grand public technique** (LinuxFr.org, Reddit, Hacker News, LinkedIn), une fois les premières remarques intégrées.
4. **Rester présent** les 24 à 48 heures qui suivent chaque publication pour répondre.

### Règles propres à chaque lieu (à vérifier avant de publier)

* **OpenPOWER Foundation** : canaux listés sur la page [Connect with us](https://openpower.foundation/guide/gettingstarted/connectwithus) (liste de diffusion, salons de discussion). Le canal exact pour une annonce de projet est à confirmer sur place. **[À vérifier]**
* **Microwatt** : pas de forum dédié connu ; passer par les canaux de l'OpenPOWER Foundation ou une *issue*/discussion sur le dépôt Microwatt, seulement avec une question technique précise. **LiteX** et **FuseSoC** : leurs dépôts GitHub et salons ; même principe.
* **Mesa** : la liste mesa-dev est décrite sur [docs.mesa3d.org/lists.html](https://docs.mesa3d.org/lists.html). **dri-devel** sert surtout aux correctifs du noyau : une annonce pure y serait hors sujet. Y poster plutôt une vraie question technique (le texte [RFC] proposé en contient trois), en texte brut. **[À vérifier]** le ton attendu en lisant quelques fils récents.
* **Hacker News** : publier un **lien simple vers le dépôt**, pas un « Show HN » : selon les [règles de Show HN](https://news.ycombinator.com/showhn.html), Show HN est réservé à quelque chose que les gens peuvent essayer, pas à de la lecture. Ajouter le premier commentaire proposé juste après. Ne jamais demander de votes. Voir les [règles générales](https://news.ycombinator.com/newsguidelines.html).
* **Reddit** : chaque sous-forum a ses propres règles d'autopromotion (r/hardware en particulier est strict). Lire la barre latérale avant de publier, publier un seul sous-forum par jour, adapter la première phrase. Sur r/RISCV, rester respectueux : le projet utilise RISC-V pour le GPU et les E/S.
* **LinkedIn** : publier depuis le profil de Xavier ; la version française pour le réseau francophone, l'anglaise pour l'international.
* **LinuxFr.org** : un journal (publication directe) ; une dépêche passe par une modération et une rédaction collaborative.
* **Conception analogique et PDK ouverts** (texte en section 3.8 de l'appel anglais) : profil le plus rare du projet, à viser dès la première vague, avec les communautés techniques proches. Pour les laboratoires (ETH Zurich, RPTU Kaiserslautern, IHP), préférer un courriel personnel à une annonce. **[À vérifier]** les règles des salons et dépôts des PDK ouverts.

### Points à garder honnêtes

* Rien n'est fabriqué ; pas de délai promis.
* Les chiffres de fréquence et de coût viennent d'études marquées « estimé » ou « à vérifier ».
* La gouvernance (association) et le financement (pré-commandes) sont envisagés, pas en place.
* Conseil : ne citer ni NVIDIA ni aucun fabricant par son nom dans les textes publics : parler des « principaux fabricants de GPU ».

---

## Posting guide (EN)

### Suggested posting order

1. **Prepare a welcome before posting.** Done on 2026-12-05: each "good first work item" has its own bilingual issue (#23 to #40, label `good first issue` plus a domain label), and a "Propose a work item" template is in `.github/ISSUE_TEMPLATE/`. Enabling GitHub Discussions (Settings → General → Features) would help for questions; otherwise issues are enough. The Matrix/Discord space described in [`docs/community/launch-kit.md`](../community/launch-kit.md) does not exist yet: do not mention it until it is created.
2. **Closest technical communities first** (OpenPOWER, Microwatt/LiteX/FuseSoC, Mesa): they can challenge the choices before wider exposure.
3. **Then the broader technical public** (LinuxFr.org, Reddit, Hacker News, LinkedIn), once the first feedback is folded in.
4. **Stay around** for 24 to 48 hours after each post to answer.

### Venue-specific rules (check before posting)

* **OpenPOWER Foundation**: channels listed on the [Connect with us](https://openpower.foundation/guide/gettingstarted/connectwithus) page (mailing list, chat). The exact channel for a project announcement is to be confirmed there. **[To verify]**
* **Microwatt**: no known dedicated forum; use the OpenPOWER Foundation channels or an issue/discussion on the Microwatt repository, only with a precise technical question. **LiteX** and **FuseSoC**: their GitHub repositories and chat rooms; same principle.
* **Mesa**: the mesa-dev list is described at [docs.mesa3d.org/lists.html](https://docs.mesa3d.org/lists.html). **dri-devel** is mostly for kernel patches: a pure announcement would be off-topic there. Post a real technical question instead (the proposed [RFC] text contains three), in plain text. **[To verify]** the expected tone by reading a few recent threads.
* **Hacker News**: submit a **plain link to the repository**, not a "Show HN": per the [Show HN rules](https://news.ycombinator.com/showhn.html), Show HN is for something people can try, not reading material. Add the proposed first comment right after. Never ask for votes. See the [general guidelines](https://news.ycombinator.com/newsguidelines.html).
* **Reddit**: each subreddit has its own self-promotion rules (r/hardware is strict). Read the sidebar before posting, post to one subreddit per day, adapt the first line. On r/RISCV, stay respectful: the project uses RISC-V for the GPU and I/O.
* **LinkedIn**: post from Xavier's profile; French version for the French-speaking network, English for the international one.
* **LinuxFr.org**: a *journal* (posted directly); a *dépêche* goes through moderation and collaborative editing.
* **Analog design and open PDKs** (text in section 3.8 of the English call): the project's rarest profile, to target in the first wave, alongside the closest technical communities. For labs (ETH Zurich, RPTU Kaiserslautern, IHP), prefer a personal email over an announcement. **[To verify]** the rules of the open PDK chat rooms and repositories.

### Keeping it honest

* Nothing is manufactured; no dates promised.
* Frequency and cost figures come from studies marked "estimated" or "to verify".
* Governance (association) and funding (pre-orders) are planned, not in place.
* Suggestion: do not name NVIDIA or any vendor in public texts: say "the main GPU vendors".
