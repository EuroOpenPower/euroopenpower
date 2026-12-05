# ADR-008: Full Openness Over Performance, No Schedule Constraint

* **Date:** 2026-12-04
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the 2026-12-04 design discussions
* **Discussion:** 2026-12-04 design discussions

## 1. Context and Problem Statement
Some choices pit a faster but partly closed solution against a fully open but slower one (e.g. off-the-shelf Wi-Fi 7 with closed firmware vs. older Wi-Fi with free firmware).

## 2. Considered Options
* **Option A:** favour performance and accept some closed components.
* **Option B:** favour full openness, even at the cost of performance or time.

## 3. Decision
**Option B.** When they conflict, full openness wins over performance. The project has no schedule constraint: it is a long-term effort run by volunteer engineers, avoiding R&D costs.

## 4. Rejected Alternatives and Why
* **Performance first:** would contradict the goal of a 100% open hardware board, which is the project's reason to exist.

## 5. Rationale and Consequences
* **Pros:** a simple guideline for future trade-offs; consistent with the zero-blob rule in `CONTRIBUTING.md`.
* **Trade-offs / Constraints:** numeric goals (3 GHz, Wi-Fi 7, etc.) are targets, not requirements: no closed component will be accepted to meet them. For Wi-Fi, free-firmware options will be studied first.

## 6. Open Uncertainties
None.
