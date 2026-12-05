# ADR-018: The GPU's primary mission is to be a reliable 3D GPU for users

* **Date:** 2026-12-05
* **Status:** Accepted
* **Decided by:** Xavier Bertaux (@bertauxx72), project founder
* **Written by:** Claude (AI assistant), at Xavier Bertaux's request, from his message of 2026-12-05
* **Links:** complements ADR-010 (Vortex GPU) and ADR-016 (open APIs); applies to the "AI GPU for datacenters" open topic in the index; consistent with the project mission (registry index).

## 1. Context and problem
The "AI GPU for datacenters" open topic considers, in the long run, an AI variant of the GPU. Yet major vendors (NVIDIA and others) are turning almost exclusively to AI, which is more profitable, and neglecting graphics card users. Xavier Bertaux does not want the project's GPU to go down the same path.

## 2. Options considered
* **Option A:** let the GPU's priorities follow demand, AI included.
* **Option B:** state that the GPU's primary mission is reliable 3D rendering for users, and that an AI variant must never divert it from that mission.

## 3. Decision
**Option B.**
* The project GPU's **primary mission** is to be a **reliable 3D GPU for users** (display, 3D rendering, OpenGL and Vulkan, per ADR-016).
* A possible AI or datacenter variant is **secondary**. It must never divert the GPU from this mission: no removal or weakening of graphics features in favour of AI, no priority given to AI in the consumer GPU roadmap.
* If an AI version ever exists, it will be a **separate variant** (dedicated chip or configuration), without taking resources away from the 3D GPU.

## 4. Rejected alternatives and why
* **Option A:** this is exactly the shift criticised in NVIDIA and other vendors. It goes against the project mission, which aims to guarantee users an open, long-lasting GPU.

## 5. Rationale and consequences
* **Benefits:** a clear direction for contributors and manufacturers; a written safeguard against the drift seen on the market.
* **Constraints:** GPU architecture choices (units, memory, drivers) are judged first on 3D rendering. Blocks useful for AI (matrix units, for example) remain possible if they do not penalise graphics.

## 6. Uncertainties / to verify
* The line between "a block useful for both uses" and "a block that diverts the GPU" will be drawn case by case, in new ADRs.
