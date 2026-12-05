---
name: "Proposer un chantier / Propose a work item"
about: "Un chantier délimité, bilingue FR/EN / A scoped work item, bilingual FR/EN"
title: "[Chantier] Titre FR / Title EN"
labels: ["help wanted"]
---

<!--
FR : remplissez les deux langues si vous le pouvez ; sinon écrivez dans une seule, un autre contributeur traduira.
Ajoutez ensuite une étiquette de domaine (cpu, gpu, board, software, kernel, firmware, fpga, asic, rtl, verification, dsp, legal, documentation).
EN: fill in both languages if you can; otherwise write in one, another contributor will translate.
Then add a domain label (cpu, gpu, board, software, kernel, firmware, fpga, asic, rtl, verification, dsp, legal, documentation).
-->

## 🇫🇷 Français

### Objectif
<!-- Ce que le chantier doit produire, en une ou deux phrases. -->

### Contexte
<!-- Liens vers les ADR (docs/decisions/) et études (docs/studies/) concernées. -->

### Compétences et niveau
<!-- Compétences nécessaires. Niveau : Débutant / Intermédiaire / Avancé. -->

### Premiers pas concrets
1.
2.
3.

### Critère de fin
<!-- Comment saura-t-on que c'est fini ? Livrable vérifiable (PR, rapport FR/EN, tests verts…). -->

### Règles
- ISA OpenPOWER approuvée uniquement, aucune instruction maison ni espace sandbox (ADR-004).
- Aucun blob ni firmware fermé (ADR-011, `CONTRIBUTING.md`).
- Licences (ADR-009) : CERN-OHL-S-2.0 pour le matériel, GPL-3.0-or-later pour les firmwares, GPL-2.0 pour le noyau, MIT pour Mesa ; le code tiers garde sa licence. En-tête SPDX dans chaque nouveau fichier.
- Commits signés (DCO) : `git commit -s`, avec votre vrai nom.
- Tout RTL a son banc de test (`sim/cocotb/` ou `sim/verilator/`) et respecte `docs/memory-map.md`.
- Tout document existe en français et en anglais.
- En cas de doute (timings, brochages, cas limites de l'ISA, licences), le signaler au lieu de deviner.

---

## 🇬🇧 English

### Goal
<!-- What the work item must produce, in one or two sentences. -->

### Context
<!-- Links to the relevant ADRs (docs/decisions/) and studies (docs/studies/). -->

### Skills and level
<!-- Skills needed. Level: Beginner / Intermediate / Advanced. -->

### First concrete steps
1.
2.
3.

### Definition of done
<!-- How will we know it is done? A checkable deliverable (PR, FR/EN report, green tests…). -->

### Rules
- Approved OpenPOWER ISA only, no custom instructions or sandbox space (ADR-004).
- No blobs or closed firmware (ADR-011, `CONTRIBUTING.md`).
- Licences (ADR-009): CERN-OHL-S-2.0 for hardware, GPL-3.0-or-later for firmware, GPL-2.0 for the kernel, MIT for Mesa; third-party code keeps its licence. SPDX header in every new file.
- Signed-off commits (DCO): `git commit -s`, with your real name.
- All RTL has a testbench (`sim/cocotb/` or `sim/verilator/`) and follows `docs/memory-map.md`.
- Every document exists in French and English.
- When unsure (timings, pinouts, ISA edge cases, licences), say so instead of guessing.
