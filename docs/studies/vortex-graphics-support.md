# Study: Vortex graphics and compute support (OpenGL, Vulkan, OpenCL, CUDA/HIP)

> **Study document, not a decision.** Decisions are in [`docs/decisions/`](../decisions/README.md); where they differ, the ADRs prevail. This study answers the "actual state to be verified" point of ADR-016 (GPU APIs) and complements ADR-010 (Vortex GPU).
>
> Written on 5 December 2026 by Claude (AI assistant), at the request of Xavier Bertaux (@bertauxx72), for volunteer engineers. *Version française : [support-graphique-vortex.md](support-graphique-vortex.md).*

## Summary

- **OpenGL / OpenGL ES: no.** The current Vortex repository contains no OpenGL driver or test. The 2021 paper announced OpenGL, but that path no longer exists in the tree.
- **Vulkan: yes, in simulation, partially.** A Mesa driver called **vortexpipe** exists in a Mesa fork. It is tested in continuous integration (79 test programs) on the SimX simulator, and some on RTL simulation. It has not passed the Vulkan conformance test suite (CTS), and whatever it cannot do falls back to the host processor.
- **OpenCL: yes, version 1.2,** through PoCL, without double precision (fp64) or half precision (fp16).
- **Graphics hardware: present in RTL.** Rasterizer, texture unit, output merger (depth, stencil, blending) and ray-tracing unit, tested in RTL simulation.
- **For our board (Linux ppc64le), all integration work remains:** the whole stack is built and tested on x86_64 only, there is no Linux kernel driver (DRM), no display controller, and the Mesa driver is not part of upstream Mesa.

Answer to Xavier: Vortex is not OpenGL-compatible today. The target is full (desktop) OpenGL and Vulkan, not OpenGL ES. To start with: **Zink** (OpenGL on top of Vulkan, already in Mesa), once the Vulkan driver is solid, with only one driver to maintain. In the long run: a real native OpenGL 4.6 driver, once the chip has evolved (Xavier's direction). This is a deduction, not tested.

## Scope and method

- **Source examined:** the project fork [`EuroOpenPower/vortex`](https://github.com/EuroOpenPower/vortex), commit `672886f404654667195e55a7cc36a362dd925ff7` (the one pinned in `fusesoc.conf`), `VORTEX_VERSION=3.0`, `TOOLCHAIN_REV=v3.0.4`.
- **What was done:** reading the RTL code, software sources, design documentation (`docs/designs/`) and the continuous-integration test catalogue (`ci/testcases/`).
- **What was not done:** nothing was built or run. The Mesa fork (`vortexgpgpu/mesa`) could not be read directly (network access blocked); everything about it comes from the Vortex documentation.

**Evidence levels:**

- **[V] Verified:** observed in the repository files (code, tests, CI catalogue).
- **[D] Documented:** stated by the Vortex documentation, not reproduced by us.
- **[X] Deduced:** our analysis, to be confirmed by experiments.

## Summary table

| API / feature | State in Vortex | Where it is tested | Evidence |
| :-- | :-- | :-- | :-- |
| OpenGL / OpenGL ES | Absent | Nowhere | [V] |
| Vulkan (graphics + compute) | vortexpipe driver in a Mesa fork, partial coverage, CPU fallback | CI: 79 tests on SimX, a few on RTL | [V] tests, [D] driver |
| Vulkan ray query (`VK_KHR_ray_query`) | Partial, CPU fallback for acceleration-structure builds | CI SimX and RTL (`raytrace`) | [V] tests, [D] limits |
| Vulkan ray-tracing pipeline | No | — | [D] |
| OpenCL | 1.2 full profile, via PoCL; no fp64/fp16 | CI: 47 tests; OpenCL CTS run on SimX | [V] tests, [D] CTS |
| HIP (AMD) | Via chipStar → SPIR-V → PoCL | CI: 4 tests | [V] |
| CUDA | Via CuPBoP (translation) | Nightly CI, script | [V] |
| Tensor compute | TCU unit (WGMMA, 2:4 sparsity) | RTL + tests | [V] |

## 1. Graphics hardware (RTL)

Verified in `hw/rtl/` [V]:

- **`raster/`**: rasterizer (edge equations, tiles, early-Z, fragment launch onto the cores).
- **`tex/`**: texture unit (addressing, 7 formats, bilinear and trilinear filtering, border).
- **`om/`**: output merger (the ROP equivalent): depth, stencil, blending, logic ops, multiple render targets (MRT).
- **`rtu/`**: ray-tracing unit (BVH traversal, box and triangle intersection).
- **`tcu/`**: tensor cores; **`cp/`**: command processor; **`vm/`**: virtual memory (MMU).
- **`VX_graphics.sv`** groups rasterizer and output merger; texture and ray tracing sit in each *socket*.

Key points for engineers:

- The fixed-function units compute in **fixed point**, not floating point ("mobile class") [D]. What these units cannot do goes through a software fallback running on the GPU's own cores, not on the host [D].
- The documentation states that the critical path for acceleration on FPGA (Alveo U55C) is **timing sign-off at 300 MHz**, not yet done [D].
- **No display controller** (video scan-out, DisplayPort output) exists in Vortex [V: no occurrence]. Our `docs/memory-map.md` already plans a top-priority "video scan-out" client on the VRAM: it is a block to design separately.
- Vortex exposes an **AXI** memory interface (`hw/rtl/Vortex_axi.sv`) [V], while `docs/memory-map.md` puts the VRAM on **TileLink**. An AXI-to-TileLink bridge will be needed [X].

## 2. Vulkan: the vortexpipe driver

**What exists:**

- **vortexpipe** is a Gallium driver in the [`vortexgpgpu/mesa`](https://github.com/vortexgpgpu/mesa) fork, branch `vortex_3.1`, based on Mesa `25.1.0` [D] (`docs/building_toolchain.md`).
- It runs **on top of llvmpipe** (Mesa's software renderer) and goes through **lavapipe** (Mesa's software Vulkan front end). It overrides only the functions it can accelerate and forwards everything else to llvmpipe, i.e. to the **host CPU** [D] (`docs/designs/vortexpipe_architecture.md` §1.1, §1.5).
- Shaders are compiled on the host: NIR → LLVM IR → RISC-V `.vxbin` binary [D].
- **Tests [V]:** 79 programs in `tests/vulkan/` (triangle, depth, stencil, blending, MSAA, MRT, 1D/3D/cube textures, shadows, instancing, ray queries, etc.). The `ci/testcases/vulkan.yaml` catalogue runs the whole suite on **SimX** and on the **xrt** driver, and a few cases (`raytrace`, `multidraw`) on **RTL simulation**.
- **Strict mode [V]:** tests run with `MESA_VORTEX_STRICT=1` by default (`tests/vulkan/common.mk`), which forbids silent fallback to the CPU. A passing test therefore really ran on Vortex. Exception: the ray-query tests use `STRICT=0`.

**What is missing [D]:**

- **No Vulkan CTS on hardware** (`graphics_hardware_stack.md` §7). The advertised version is lavapipe's (1.4); the real target is Vulkan 1.3 + ray tracing.
- **Known conformance gaps**, accepted without error but with a wrong result: anisotropic filtering ignored, mirror-clamp reduced to clamp, alpha test, depth bounds and alpha-to-coverage ignored, some blend factors reduced to ONE, depth clamp ignored; no guardband; silent overflow beyond 65,535 pixels wide or 2^20 primitives per call (§1.5.1, §3).
- **CPU fallback** for lines and points, 2x/8x MSAA, some non-perspective varyings, and ray-tracing acceleration-structure builds (§1.5.1, ray tracing §11).
- **No ray-tracing pipeline** (`traceRays`, recursion); only ray queries exist.
- **Traceability:** the documentation says the v3.0.4 prebuilt Mesa comes from a commit (`d6393456d15`) **not yet published** on the public repository. For our auditability requirement, we will need a public, reproducible commit [D, to be verified].

## 3. OpenGL and OpenGL ES

- **No OpenGL driver, test or documentation** in the repository [V] (search in `docs/`, `sw/`, `tests/`, `ci/`). Vortex's Mesa is built with `vulkan-drivers=swrast` (lavapipe); nothing documents using vortexpipe behind Mesa's OpenGL front end [D].
- The 2021 Vortex MICRO paper announced "OpenCL and OpenGL": that claim refers to an older version and no longer matches the current tree.
- **Two possible paths [X]:**
  1. **Zink**: Mesa's OpenGL driver that runs on top of any Vulkan driver. This is the cheapest path, but it depends on the quality of the Vulkan driver.
  2. **Plug vortexpipe into Mesa's OpenGL front end**: vortexpipe being a Gallium driver, this is possible in theory, but nothing is built or tested.
- **Project target:** **full** OpenGL (desktop OpenGL, version 4.x) and Vulkan. OpenGL ES is not a priority target (Xavier Bertaux's preference, 2026-12-05): it is mainly used for phones and ARM integrated GPUs. Zink also provides OpenGL ES at no extra cost [X].
- **Xavier Bertaux's direction (2026-12-05):** **Zink to start with**, then, in the long run, a **real native OpenGL 4.6 driver** once the GPU chip has evolved. Zink gives OpenGL quickly with a single (Vulkan) driver; the native driver will come when the hardware justifies that second work item.
- The OpenGL level Zink reaches depends on the Vulkan features the driver provides [X].

## 4. OpenCL, HIP and CUDA

- **OpenCL [D]:** PoCL, OpenCL 1.2 full profile (`docs/designs/opencl_on_vortex.md` §6). 64-bit integers yes; **fp64 and fp16 not advertised**; images in software (2D reads can go through the texture unit). The OpenCL CTS is run per category on SimX. Known limit: 3D image sampling crashes the compiler. **No OpenCL 3.0.**
- **Tests [V]:** 47 programs in `tests/opencl/` (Rodinia, sgemm, etc.).
- **HIP [V/D]:** chipStar → SPIR-V → PoCL → Vortex; 4 tests (`tests/hip/`).
- **CUDA [V]:** CuPBoP integration run nightly by script (`ci/testcases/integration/cupbop.yaml`). CuPBoP licence and coverage not checked (open point of ADR-016).

## 5. What is missing for our board (Linux ppc64le)

These points are not about Vortex itself, but about integrating it into our board.

1. **No ppc64le host [V].** The whole chain is documented and prebuilt for x86_64 (Ubuntu 22.04, RHEL 9); the ICD file is named `lvp_icd.x86_64.json`. We will need to build for `powerpc64le-linux-gnu`: LLVM (PowerPC and RISC-V targets), Mesa with vortexpipe, PoCL, chipStar and the Vortex runtime.
2. **Shader compilation and host fallback [X].** Shaders are compiled by LLVM on the CPU, and anything not accelerated runs in llvmpipe on the CPU. With Microwatt (in-order, no VMX/VSX, about 100 MHz on FPGA), this fallback will be very slow. Goal: zero fallback in normal use (strict mode), and a compiled-shader cache.
3. **No Linux kernel driver [V].** The runtime backends (`sw/runtime/`: simx, rtlsim, opae, xrt, aved, firesim, gem5, foldsim) are either simulators or PCIe FPGA cards driven by vendor tools (Intel OPAE, AMD/Xilinx XRT). We will need:
   - a Linux **DRM driver** (GPL-2.0, mainline, in the spirit of ADR-015): VRAM allocation, virtual memory and IOMMU, command queue, synchronisation;
   - a **new runtime backend** (`libvortex-<name>.so`) talking to that driver.
4. **No display [V].** A display controller (VRAM scan-out, DisplayPort) and its KMS driver are needed. Today, presentation goes through the CPU.
5. **Upstream Mesa [X].** vortexpipe lives in a fork and patches llvmpipe's function tables at run time. This is probably not acceptable as-is in upstream Mesa. In the long run, a **native Vulkan driver** in Mesa is the durable path, but it is a very large work item.
6. **Conformance.** The Vulkan and OpenCL CTS must be run on our hardware. Claiming conformance with the Khronos Group requires a paid membership (see ADR-016).
7. **Mesa version [D].** The fork is based on Mesa 25.1.0 and will have to track upstream releases.

## 6. Proposed work items for volunteers

In logical order; none is decided yet.

| # | Work item | Skills | Depends on |
| :-- | :-- | :-- | :-- |
| G1 | Reproduce the Vortex CI (SimX) on x86_64: Vulkan, OpenCL, graphics tests; publish the results | Linux, Make, CI | — |
| G2 | Build LLVM, Mesa/vortexpipe, PoCL and the Vortex runtime for `powerpc64le-linux-gnu`, and run SimX on a ppc64le host (QEMU or POWER machine) | Toolchains, Mesa | G1 |
| G3 | Get a public, reproducible commit of the Mesa fork; fork it into EuroOpenPower and pin it | Git, Mesa | — |
| G4 | Run the Vulkan CTS and the OpenCL CTS on SimX; publish the failure list | Vulkan, OpenCL | G1 |
| G5 | Fix the conformance gaps (silent collapse), then reduce CPU fallbacks | Mesa, NIR, LLVM | G4 |
| G6 | Try Zink on top of lavapipe + vortexpipe for full (desktop) OpenGL; measure the version reached and what works | Mesa, OpenGL | G1 |
| G7 | Specify the Vortex Linux DRM driver and the matching runtime backend | Linux kernel, DRM | Chip interface (G9) |
| G8 | Design the display controller (VRAM scan-out, DisplayPort) and its KMS driver | RTL, DisplayPort, DRM/KMS | memory-map |
| G9 | AXI (Vortex) to TileLink (VRAM) bridge and CPU–GPU link; cocotb/Verilator tests | RTL, verification | memory-map |
| G10 | Long term: native OpenGL 4.6 driver in Mesa (Gallium), once the GPU chip has evolved (Xavier Bertaux's direction) | Mesa, OpenGL, compilers | G5, G6, evolved GPU chip |

## 7. Uncertain points

- The exact content of the Mesa fork (`vortexgpgpu/mesa`, branch `vortex_3.1`) was not read directly; everything about it comes from the Vortex documentation.
- How many Vulkan tests actually pass today is unknown: only their presence in the CI catalogue is verified, not the results of recent runs.
- The `isa-4` case of the Vulkan catalogue targets the `xrt` driver; whether that is a real card or an emulator is not verified.
- Mesa/llvmpipe performance on Microwatt is not measured; "very slow" is a deduction.
- Whether full OpenGL through Zink works on this Vulkan driver is not tested.
