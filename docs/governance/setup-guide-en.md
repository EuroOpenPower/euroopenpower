# Setup guide: creating the EuroOpenPower association (French "loi 1901")

> **Not legal advice.** Guide written by Claude (AI assistant) at Xavier Bertaux's request on 2026-12-05, based on the official pages checked that day (sources at the end). Rules and amounts may change: check them before each step. [Section 7](#7-points-for-legal-review) lists the points for a lawyer to review.
>
> Goes with the [draft statutes](association-statutes-en.md). *French version (authoritative): [fiche-pratique-creation.md](fiche-pratique-creation.md).*

## 1. At a glance

| Question | Answer | Source |
| :-- | :-- | :-- |
| How many founders? | **At least two** (seven in Alsace-Moselle: Bas-Rhin, Haut-Rhin, Moselle, where the procedure differs). | service-public F1120 |
| Is a president or treasurer required? | **The law imposes no body or title.** The declaration must name the people in charge of administration, and the filed statutes must be signed by **at least two officers**. A treasurer is therefore not mandatory; it is recommended (bank, pre-orders). The statutes offer a president + treasurer option and a collegial option. | service-public F1119; 1901 law, art. 5 |
| Capital? | None. | 1901 law |
| Cost of creation? | **€0**: the declaration is free, and publication in the *Journal officiel des associations* (JOAFE) is **free**. | service-public F34721 (checked 7 Oct 2025) |
| Time? | Receipt within **5 days** of a complete file (sometimes longer); JOAFE publication **within 10 days** of receipt by the Dila, on Tuesdays. Allow 2 to 4 weeks in practice. | F1119, F34721 |
| Personal commitment? | No contribution or guarantee required. Only the association's assets answer for its debts; an officer is personally liable only for mismanagement. | statutes art. 11; to confirm (section 7) |
| If the project stops? | Dissolution by extraordinary meeting, then a free online declaration. | statutes art. 24 |
| Founders' nationality? | No nationality requirement: a foreign national may found or run an association in France. | 1901 law, since the law of 9 October 1981 |

## 2. Steps

1. **Find at least one second founder** (preferably an adult) willing to be an officer with Xavier.
2. **Check the name.** Search "EuroOpenPower" in the JOAFE (journal-officiel.gouv.fr, associations section) and in the INPI trademark database (data.inpi.fr) to avoid a conflict.
3. **Choose the registered office.** An officer's home is possible; check the lease or co-ownership rules allow it.
4. **Finalise the statutes**: fill in the brackets, choose option A or B in Article 16, decide the option in Article 18, have them reviewed (section 7).
5. **Hold the founding meeting** (may be by video conference): adopt the statutes, appoint the officers, write minutes.
6. **Declare online** via the **e-Création** service on service-public.gouv.fr (Service-Public account, association space). Documents:
   * statutes **dated and signed by at least two officers** (surname, first name, role);
   * **minutes** of the founding meeting, signed by at least one officer;
   * **list of officers**: name, occupation, address, nationality;
   * a mandate, if someone else files.
   **Warning:** put **no date of birth** in the statutes, minutes or mandate, or the declaration may be rejected (outside Alsace-Moselle).
7. **Receipt** with the **RNA number** (W + 9 digits), in the association space. Keep it.
8. **JOAFE publication** (automatic, free). The association gains legal capacity from this publication. Download and keep the proof.
9. **After creation:** open a bank account; request a SIREN/SIRET number from Insee if the association receives grants, employs staff or has an activity subject to commercial taxes; take out civil liability insurance (recommended); adopt the internal rules; update `NOTICE.md` with the official name.

## 3. Costs to expect (optional)

| Item | Order of magnitude | Note |
| :-- | :-- | :-- |
| Creation, JOAFE publication | €0 | Official |
| Association bank account | a few euros a month | Depends on the bank; some offers are free |
| Civil liability insurance | a few tens of euros a year | Not checked, ask for quotes |
| INPI trademark filing | about €190 for one class, online | **To check on inpi.fr**; useful for Article 23 |
| Domain name | a few euros a year | If needed |

None of these is a personal commitment of the founders: the association pays them from its own resources.

## 4. Pre-orders and tax

* A loi 1901 association may sell, provided its statutes allow it (Article 4) and it distributes no profit.
* **Commercial-tax allowance:** an association with non-profit management, whose non-profit activities remain predominant, is exempt from commercial taxes if its annual commercial income stays below a threshold revised every year: **€81,051 for 2026** according to a secondary source, **to be confirmed on BOFiP** (BOI-IS-CHAMP-10-50-20-20).
* Pre-orders of FPGA boards and then chips may **exceed this threshold**. The association would then pay corporate tax, VAT and CFE on that activity, or would have to entrust it to a separate structure (commercial subsidiary, manufacturing partner). To be studied before the first campaign.
* **Tax receipts for donations** require the association to be of general interest (a scientific or educational purpose may qualify), which selling products can jeopardise. Ask the tax administration for a **tax ruling (rescrit)** before issuing any receipt.
* Pre-order money is customer advances: write clear general terms, including refunds if a series is abandoned (statutes, Article 14).

## 5. Contributors from outside the European Union

The project wants two things: to welcome contributions from all over the world, and to guarantee that none of them changes the specification (no backdoor, auditable firmware).

The draft statutes protect the specification **through rules, not nationality**:

* founding principles locked: they can only be strengthened, unanimously (Articles 3 and 18, section 8);
* no decision-making right attached to funding (Article 13, Xavier's requirement);
* a technical committee elected on public contributions, with declarations of interest and abstention, including for any obligation to pass on information or insert a hidden feature (Article 17);
* public decisions with names (Article 19);
* fully open code, so anyone can audit it.

**Option rejected (decision by Xavier Bertaux, 2026-12-05):** reserving technical-committee or board seats for EU nationals or residents. Nationality ("membership of a nation") and place of residence are among the discrimination grounds prohibited by Article 225-1 of the French Criminal Code. Xavier Bertaux confirmed that engineers from any country are welcome: the specification is protected by rules, not nationality.

## 6. Possible move to Switzerland

A French association cannot simply "move" to Switzerland. The possible route is to create a Swiss association (Swiss Civil Code, Article 60 et seq.), then dissolve the French association and allocate its assets to the Swiss one (statutes, Article 25). The drawbacks already noted in the register still apply: strict accounting, a qualified accountant, a Swiss bank account.

## 7. Points for legal review

1. Validity of **refusing membership** and of **exclusion** based on non-compliance with the founding principles (Articles 8 and 10).
2. Article 18 majorities for the other articles (two thirds, quorum of half) and remote voting counting towards the quorum.
3. Wording of **Article 13** (independence from funders) with respect to patronage, sponsorship and public or EU grant agreement rules.
4. **Pre-orders**: rules on advances, general terms of sale, consumer law (withdrawal right for distance selling), legal warranty, refunds if abandoned.
5. **Tax**: commercial-tax allowance, ring-fencing or subsidiary, tax ruling for donation receipts.
6. **Electronic voting** and remote meetings: security and proof.
7. **Trademark**: collective mark or certification mark, and link with the trademark policy in `NOTICE.md`.
8. Validity of the **allocation** of assets and trademark on dissolution, and of the transfer to a Swiss association.
9. **Officers' liability** for products sold (defective-product liability, CE conformity).
10. **Scope of the lock clause** (Article 18): validity of unanimity of all members, prior unanimity of the board in office, the double vote 12 months apart, the ratchet clause; risk from the ban on perpetual commitments (section 8).
11. **Foundation or endowment fund** holding the trademark: form, cost, timing (section 8).

## 8. Making the principles last: what is possible and its limits

Xavier Bertaux wants nobody, in the future, to be able to change the project's specification, as the project is meant to last for decades.

**What the statutes provide (Articles 3, 18, 22 and 24):** locks based on rules only, as the statutes must depend on no individual (decision by Xavier Bertaux, 2026-12-05).


* the founding principles can only be **strengthened**, never weakened (a "ratchet" clause);
* even to strengthen them, **unanimity of all voting members** is required, at **two meetings at least 12 months apart**, and, before each, **unanimity of the board members in office** (Xavier Bertaux's request). A vacancy cannot block this vote: only members in office vote, and a board reduced to fewer than two members must first be completed. As board members are also members of the association, their consent was already required; this separate vote mainly adds a formal, written, named step before any meeting;
* a contrary resolution is deemed contrary to the purpose, and any member may ask for its annulment;
* on dissolution, assets and the trademark may only go to a body that takes over the same principles;
* the association holds no assigned copyright: it cannot, on its own, change the licence of what has been published.

**Important distinction:** the statutes freeze the **principles** (openness, no closed code, no backdoor, strict OpenPOWER ISA, no fees for manufacturers, independence), not the detailed **technical choices**. Those must be able to evolve: the project has already replaced A2O with Microwatt (ADR-012). Freezing the technology for decades would doom the project to obsolescence.

**Limits, to be confirmed by a lawyer:**

1. **An absolute ban is not guaranteed.** An association is a contract between its members. A clause forbidding any amendment forever is not guaranteed in court: if all members of a future generation wanted to change the statutes, or dissolve the association and create another, a court is unlikely to stop them. The French Civil Code also prohibits perpetual commitments (Article 1210), which could be invoked. *Not checked against specific case law: uncertainty flagged.*
2. **The real lock is the licence.** Everything published under CERN-OHL-S or GPL stays so forever: a granted licence cannot be withdrawn for copies already distributed, and without rights assignment, changing the licence would need every contributor's consent. An association that drifted could never close the work already done; anyone could carry on the open project under another name.
2. **The trademark is the second lock.** Whoever holds the trademark decides who may claim "EuroOpenPower compliant". Entrusting it, in time, to a more stable structure (see below) protects the name.
3. **A foundation is more stable than an association.** Under Swiss law, a foundation's purpose can only be changed by the supervisory authority if it has become unlawful, immoral or impossible to achieve (Swiss Civil Code, Art. 86); since 1 January 2024 the founder may reserve in the deed a right to amend it, at most every ten years (Art. 86a). A foundation has no voting members: its purpose is near-unalterable. In France, a foundation or endowment fund requires an initial endowment (amount to check). **Longer-term path:** once the project has resources, create a foundation (preferably Swiss) to hold the trademark and guarantee the principles, while the association remains the contributors' community.

## Sources (checked on 2026-12-05)

* [Drafting the statutes of an association – service-public.gouv.fr (F1120)](https://www.service-public.gouv.fr/particuliers/vosdroits/F1120?lang=en)
* [Initial declaration of an association – service-public.gouv.fr (F1119)](https://www.service-public.gouv.fr/associations/vosdroits/F1119)
* [Publishing the creation in the Journal officiel – service-public.gouv.fr (F34721)](https://www.service-public.gouv.fr/associations/vosdroits/F34721)
* [e-Création online service – service-public.gouv.fr (R1757)](https://www.service-public.gouv.fr/particuliers/vosdroits/R1757)
* [Commercial-tax allowance – BOFiP](https://bofip.impots.gouv.fr/bofip/2659-PGP.html) and [assistant-juridique.fr (2026 amount)](https://www.assistant-juridique.fr/activite_lucrative_franchise_impots.jsp)
* [Swiss foundation: transformation and dissolution – Weka (17 September 2025, in French)](https://www.weka.ch/themes/droit/droit-des-societes/autres-formes-de-societes/article/fondation-suisse-transformation-et-dissolution-de-la-fondation/) and [Swiss Civil Code, Art. 86 to 86a](https://www.droit-bilingue.ch/fr-en/2/21/210-86-117.html)
* [Law of 1 July 1901 and decree of 16 August 1901 – Légifrance](https://www.legifrance.gouv.fr/loda/id/JORFTEXT000000668093)
