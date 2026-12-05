# Draft statutes of the EuroOpenPower association (French "loi 1901" non-profit)

> **DRAFT – not legal advice.** This text is a working proposal written by Claude (AI assistant) at the request of Xavier Bertaux, project founder, on 2026-12-05 (work item 18, issue [#40](https://github.com/EuroOpenPower/euroopenpower/issues/40)). It must be reviewed by a lawyer before filing: see the list of points to check in the [setup guide](setup-guide-en.md#7-points-for-legal-review).
>
> **The French version is the authoritative text** ([statuts-association.md](statuts-association.md)); French law requires statutes to be written in French. This English version is an informative translation for contributors.
>
> Passages in square brackets `[…]` are to be completed or chosen at founding time.

---

## Preamble

European leaders claim digital independence, yet much of the so-called "sovereign" infrastructure runs on machines, chips and firmware designed outside the European Union that nobody can audit. The founding members create this association to design, together and as fully open hardware, a computer whose every part, from the processor to the software, can be read, checked, manufactured and repaired by anyone.

The association draws on the spirit of machines built around specialised coprocessors (central processor, graphics processor, audio signal processor), with modern hardware. It is not a retro-computing project: this heritage is architectural.

Technical decisions taken before the association is created are recorded in the project's public register (`docs/decisions/` in the [EuroOpenPower/euroopenpower](https://github.com/EuroOpenPower/euroopenpower) repository). The association adopts them upon its creation.

---

## Title I – Formation, purpose, seat, duration

### Article 1 – Formation and name

An association governed by the French law of 1 July 1901 and the decree of 16 August 1901 is formed between those who adhere to these statutes, named **EuroOpenPower** [name to be confirmed once its availability is checked, see the setup guide].

### Article 2 – Purpose

The association's purpose is:

1. to design, document, prototype and promote fully open computer hardware: a central processor compliant with the OpenPOWER architecture (Power ISA), a graphics processor, an audio signal processor, a motherboard and the related software;
2. to contribute to real European digital sovereignty, from hardware to software, by making these designs freely auditable, manufacturable and modifiable;
3. to bring together volunteer contributors of any origin around this work, and to keep a public record of every decision taken;
4. to facilitate the manufacture and distribution of boards and chips derived from these designs, by itself or by any manufacturer that respects the founding principles.

### Article 3 – Founding principles

The following principles bind every body of the association, its members and its partners, **with no time limit**. They form the project's fundamental specification. They may only be **strengthened**, never weakened, under the conditions of Article 18.

Detailed technical choices (chosen processor core, process node, interfaces) remain open to revision by the Technical Architecture Committee under Article 17, provided they respect these principles: a project spanning decades must be able to follow technological change without betraying its principles.

1. **Full openness.** Hardware designs are published under a strongly reciprocal licence (CERN-OHL-S-2.0) and firmware under the GNU GPL version 3 or later, as per decision ADR-009 in the register. No design of the association may be placed under a less open or proprietary licence.
2. **No closed code, no backdoor.** No closed firmware, no closed intellectual-property block and no backdoor are allowed in the association's designs. All firmware must be auditable, modifiable and reinstallable by the user.
3. **Strict compliance with open standards.** The central processor follows the approved OpenPOWER architecture, with no instruction added by the association.
4. **Free of charge for manufacturers.** The association requires no royalty, paid certification or paid licence from manufacturers using its designs.
5. **Transparent decisions.** Every technical or institutional decision is recorded in writing, with its author and date, in a public register.
6. **Independence.** No funding, partnership or contribution, wherever it comes from, gives any right over the project's direction or over decisions taken (Article 13).
7. **Open to all.** Contributions from anyone, whatever their nationality or place of residence, are welcome, within the principles above.

### Article 4 – Means of action

To achieve its purpose, the association may in particular:

* maintain a public repository of designs, studies and decisions;
* carry out studies, prototypes, validation boards on programmable logic (FPGA) and manufactured chips;
* run **pre-orders** for FPGA boards and then for manufactured chips or boards, and sell these products, as an ancillary activity and in keeping with its non-profit management;
* register and manage a collective or conformity trademark, usable free of charge under Article 23;
* organise meetings, training and publications;
* form partnerships with research bodies, associations, foundations or companies, subject to Article 13;
* and more generally use any lawful means consistent with its purpose.

### Article 5 – Registered office

The registered office is at: [address]. It may be moved within France by decision of the board, ratified by the next general meeting.

### Article 6 – Duration

The association is created for an unlimited period.

---

## Title II – Members

### Article 7 – Membership classes

The association consists of:

* **founding members**: the natural persons who sign these statutes; they have the same rights as active members;
* **active members**: natural persons who contribute to the association's work (design, writing, translation, verification, organisation) and are up to date with any membership fee;
* **benefactor members**: natural or legal persons who support the association financially. This title is honorary: it gives **no voting right**, unless the person is also an active member, and then with a single vote;
* **partner members**: legal persons (associations, universities, companies, public bodies) that take part in the work. They have an advisory voice and do not vote.

Each member entitled to vote has **one vote only**, whatever the amount of their financial contributions.

### Article 8 – Admission

Membership is open to anyone who accepts these statutes, the founding principles and the internal rules, **regardless of nationality or place of residence**.

Applications are approved by the board. A refusal is reasoned in writing and may only be based on a conflict with the founding principles or on conduct contrary to the internal rules. The applicant may appeal to the next general meeting.

### Article 9 – Membership fee

Membership is **free or symbolic**. Any fee is set each year by the ordinary general meeting. No member is bound to any other financial commitment.

### Article 10 – Loss of membership

Membership ends by:

* resignation, sent in writing (including e-mail) to the board;
* death of the natural person or dissolution of the legal person;
* non-payment of the fee, where one exists, after a reminder left unanswered for three months;
* exclusion by the board for serious cause, in particular deliberately introducing closed code or a backdoor, or breaching the founding principles, after the person concerned has been invited to explain. The person may appeal to the general meeting.

### Article 11 – Members' liability

Only the association's assets answer for commitments made in its name. No member, founder or officer can be held personally liable for them, subject to the legal rules on officers' liability for mismanagement.

---

## Title III – Resources, independence and pre-orders

### Article 12 – Resources

The association's resources include:

* any membership fees;
* donations and patronage;
* public, European or private grants;
* proceeds from pre-orders and sales of boards, chips and products related to its purpose;
* income from events and publications;
* any other resource allowed by law.

### Article 13 – Independence from funders

1. **No donation, patronage, sponsorship, grant, partnership or other financial or in-kind contribution, whatever its amount and wherever it comes from, may change the project's direction, the founding principles, the specification, or the resolutions and decisions already taken by the association.**
2. A financial contribution gives **no seat**, **no voting right**, **no veto right**, **no priority** in decisions and no particular right over the association's designs.
3. The association **refuses** any contribution subject to conditions contrary to the founding principles, or aimed at steering technical decisions. A contribution accepted by mistake under such conditions is returned.
4. Every patronage, sponsorship, grant or partnership agreement expressly refers to this article.
5. Each year the association publishes the list of its legal-person funders and of donations from natural persons above [amount set by the internal rules], unless a natural person asks for anonymity for a donation that creates no link with decisions.

### Article 14 – Pre-orders

Sums received as pre-orders are accounted for separately and allocated to the products ordered. Pre-order terms (lead times, refund if a series is abandoned, discount granted to FPGA-board testers when ordering a manufactured version) are set by general terms adopted by the board and published before any pre-order campaign opens. A pre-order gives no right over the association's decisions.

---

## Title IV – Operation

### Article 15 – Ordinary general meeting

The ordinary general meeting includes all members entitled to vote; benefactor and partner members may attend with an advisory voice. It meets at least once a year, convened by the board by e-mail at least fifteen days in advance, with the agenda.

Given the international nature of contributors, the meeting may be held **remotely** (video conference) or in hybrid form, and votes may be cast electronically, as set out in the internal rules, which guarantee voter identification and ballot secrecy when requested.

The meeting hears the activity and financial reports, approves the accounts, sets any fee, elects the board and the Technical Architecture Committee, and deliberates on the agenda items. Decisions are taken by a majority of votes cast. A member may give a proxy to another member; no one may hold more than [two] proxies.

### Article 16 – Board

The association is run by a board of at least two people, elected for [three] years by the general meeting from among members entitled to vote. Outgoing members may be re-elected.

*[Choose one of the two options at founding time:]*

* **Option A (minimal, recommended at the start):** the board consists of a president and a treasurer; a secretary may be added as the association grows. The president represents the association; the treasurer keeps the accounts and monitors pre-orders.
* **Option B (collegial):** the board is a college of at least two co-administrators, with no president. By a published written decision, it shares among its members the representation of the association, the accounts and the secretariat; it designates who represents the association in court.

The board manages day-to-day affairs, prepares the budget and meetings, and represents the association in court and in all civil acts, through the person designated under the chosen option. The board has **no power over the technical content** of the designs, which belongs to the Technical Architecture Committee.

The first board members are appointed by the founding meeting.

### Article 17 – Technical Architecture Committee (TAC)

1. The TAC decides technical choices (decision records in the register, specification, acceptance of major contributions). It is bound by the founding principles: any decision contrary to them is void.
2. It has [three] to [nine] members, elected for [two] years by the general meeting from among active members, on the basis of their public technical contributions. Until its first election, its powers are exercised by the project founder, as stated in the decision register.
3. **Declaration of interests.** Each TAC member publicly declares their links with any funder of the association, with any semiconductor or computer-hardware manufacturer, and any legal, contractual or professional obligation that could force them to introduce a hidden feature or to pass on confidential project information. They abstain on the decisions concerned.
4. Every TAC decision is published in the public register with its rationale, the names of those who voted and the date.
5. An appeal against a TAC decision may be brought before the general meeting, which may only overturn it if it is contrary to the founding principles or the statutes.

> *Note: decided by Xavier Bertaux on 2026-12-05, no seat is reserved by nationality or residence. Engineers from any country are welcome; the specification is protected by rules (Articles 3, 13, 17 and 18).*

### Article 18 – Extraordinary general meeting and amendment of the statutes

The extraordinary general meeting is convened by the board or at the request of at least a quarter of the members entitled to vote. Only it may amend the statutes, decide dissolution or a merger.

* Amendments to the statutes require a **two-thirds** majority of votes cast, with at least half of the members entitled to vote present, represented or voting remotely. If the quorum is not met, a second meeting is convened and deliberates with no quorum.
* **Lock clause.** **Articles 3, 13, 22, 24 and this paragraph** (founding principles, independence, licences, allocation on dissolution, lock) are unalterable in substance. They may only be amended to **strengthen** the project's openness, transparency or independence, or for a purely formal correction that does not change their scope. No amendment may make a design of the association less open, allow closed code or a backdoor, impose a royalty on manufacturers, or give a funder any decision-making right.
* Even within these limits, amending these articles requires **unanimity of all members entitled to vote** (not only those present), at **two successive extraordinary general meetings at least twelve months apart**, after a written opinion of the Technical Architecture Committee published in the decision register.
* The proposed amendment must also be approved, **before each** meeting, by a written, named resolution of the **board, unanimously among its members in office** (under Option B, all co-administrators in office), published in the decision register. So that this vote can never be blocked by a vacancy, it counts only the members in office on the day of the resolution; if the board then has fewer than two members, the general meeting must first complete it.
* A resolution contrary to this lock is deemed **contrary to the association's purpose**. Any member may ask a court to annul it.

> *Note: as a matter of principle, the statutes depend on no individual: no personal consent (founder included) is required (decision by Xavier Bertaux, 2026-12-05). The lock relies on rules only.*
>
> *Legal limit (see the setup guide, section 8): under French law an association is a contract between its members; an absolute, perpetual ban on amending the statutes is not guaranteed in court, and members can always dissolve the association. The strongest lock lies elsewhere: copyleft licences and the absence of any rights assignment (Article 22).*

### Article 19 – Register of decisions

Decisions of the general meeting, the board and the TAC are recorded in writing, with their date and the names of their authors. Technical decisions and decisions affecting the founding principles are published in the project's public repository. Meeting minutes are signed by the president (or the designated representative) and another board member.

### Article 20 – Volunteering and expenses

Board and TAC positions are unpaid. Only expenses incurred for the association, with receipts and the treasurer's prior approval, may be reimbursed. No profit or share of the assets may be distributed to members.

### Article 21 – Internal rules

Internal rules, adopted by the general meeting, detail these statutes: remote voting, admission, technical decision process, declaration of interests, publication of funding. They may not contradict the statutes.

---

## Title V – Intellectual property and trademark

### Article 22 – Licences and contributions

The association's designs are published under the licences defined in the decision register (ADR-009), and may not be placed under a less open licence. Contributors keep their copyright and certify the origin of their contributions under the Developer Certificate of Origin (DCO) used in the repository. The association neither requires nor accepts **any assignment of rights**: it therefore does not hold, and can never hold on its own, the power to relicense published designs. What has been published under an open licence stays so.

### Article 23 – Trademark

The association may register a trademark identifying products that conform to its designs and principles. Its use is **free of charge**, on a simple **self-declaration of conformity** published by the manufacturer. The board, on the TAC's advice, may withdraw this right from a manufacturer whose products do not respect the founding principles (in particular by adding closed code or a backdoor), after inviting it to comply. Terms are set out in a published trademark policy.

---

## Title VI – Dissolution and transfer

### Article 24 – Dissolution

Dissolution is decided by the extraordinary general meeting by a two-thirds majority of votes cast. It appoints one or more liquidators.

Any net assets go to one or more non-profit organisations with a similar purpose (free and open hardware or software), designated by the meeting, whose statutes take over the founding principles of Article 3. They may never go to members. The designs remain published under their open licences. The trademark is transferred to the receiving organisation, which must respect Article 23, or otherwise abandoned.

Unfulfilled pre-orders are refunded from the assets first, before any allocation.

### Article 25 – Transfer to a Swiss association

If the project's growth justifies it, the extraordinary general meeting may decide, by a two-thirds majority, to continue the activity within an association under Swiss law (Swiss Civil Code, Article 60 et seq.) whose statutes take over the purpose, the founding principles and Articles 13, 22 and 23 of these statutes. This is done by dissolving this association and allocating its assets to that association, or by any other lawful means validated by legal counsel.

### Article 26 – Formalities

The president (or the designated representative), or any authorised person, carries out the declaration and publication formalities required by law, in particular declaring amendments to the statutes and changes of officers within three months.

---

Done at [town], on [date], in [number] original copies.

| Surname, first name | Role | Signature |
| :-- | :-- | :-- |
| [Xavier Bertaux] | [President] | |
| [Name] | [Treasurer, or co-administrator under Option B] | |
