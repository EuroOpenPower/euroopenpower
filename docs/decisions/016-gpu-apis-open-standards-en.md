# ADR-016: GPU APIs: open standards OpenCL and Vulkan, CUDA as optional compatibility

* **Date:** 2026-12-05
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from the discussions of 2026-12-05
* **Links:** complements ADR-010 (Vortex GPU); licences per ADR-009 (Mesa under MIT); consistent with ADR-008 (openness over performance) and ADR-015 (mainline Linux drivers).

## 1. Context and problem
Vortex's documentation refers to CUDA: as a programming model for its APIs, and in its references (NVIDIA guides, research papers). CUDA is the most widely used GPU computing language, but NVIDIA alone controls its definition, and its tools (the `nvcc` compiler, libraries) are closed. The project must choose which APIs its GPU supports first.

## 2. Options considered
* **Option A:** target CUDA as the main API, to benefit from existing software.
* **Option B:** target the Khronos Group's open standards, **OpenCL** (compute) and **Vulkan** (graphics and compute), and offer CUDA only as optional compatibility.

## 3. Decision
**Option B.**
* **Main APIs:** **OpenCL** and **Vulkan**, open standards published by the Khronos Group. Vortex already supports them: OpenCL 1.2 through PoCL, Vulkan through Mesa (according to its documentation; actual state to be checked).
* **CUDA:** **optional** compatibility only, through translation with free tools (for example CuPBoP, which converts CUDA code). No closed NVIDIA tool is used, and the project never depends on CUDA.
* **HIP (AMD):** same status as CUDA, if used (Vortex supports it through chipStar, which goes through OpenCL or SPIR-V).

## 4. Rejected alternatives and why
* **Option A:** NVIDIA alone controls the language and can change it or restrict its use. Its tools are closed, which goes against `CLAUDE.md` (zero proprietary blobs) and ADR-011. The project would depend on a non-EU player, which goes against the sovereignty mission.

## 5. Rationale and consequences
* **Benefits:** open, documented standards that anyone can implement; free software stacks already shipped by Linux distributions (Mesa, PoCL); independence from NVIDIA.
* **Constraints:** some software exists only for CUDA. It will go through optional translation, with uncertain performance and coverage.
* **Conformance:** claiming OpenCL or Vulkan conformance and using their logos requires passing the Khronos Group conformance tests, with a paid membership. The project can implement these standards without that certification.

## 6. Uncertainties / to verify
* **Actual state in Vortex:** OpenCL 1.2 only (not OpenCL 3.0); Vulkan goes through the "vortexpipe" Mesa driver, in a Mesa fork, with partial coverage tested in simulation. Details in the study [`vortex-graphics-support.md`](../studies/vortex-graphics-support.md); hardware testing still to do.
* **CuPBoP:** licence, maturity and fit with Vortex to be checked before any use.
* **Khronos certification:** cost and conditions to be checked; to be weighed against the refusal of paid certifications (registry index, ADR-009).
