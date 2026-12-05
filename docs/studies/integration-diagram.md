# Simplified board integration diagram

*Version française : [schema-integration.md](schema-integration.md).*

**Status: study, not a decision.** This diagram shows the intended setup as of today (December 2026). The decision records prevail: see [`docs/decisions/`](../decisions/README.md).

```mermaid
flowchart TB
    DRAM[("System DRAM")]
    FLASH[("Boot SPI flash")]

    subgraph SOC["OpenPOWER CPU SoC"]
        CPU["Microwatt CPU, 8 cores<br/>coherent L2/L3 caches"]
        IOMMU["Mandatory IOMMU (ADR-015)<br/>single gate for all DMA"]
        CPU --- IOMMU
    end

    DRAM <--> CPU
    FLASH --> CPU

    subgraph GPUC["GPU chip"]
        GPU["Vortex GPU"]
        VRAM[("Dedicated VRAM")]
        GPU <--> VRAM
    end

    subgraph DSPC["DSP chip"]
        DSP["Audio DSP (PULP)"]
        DMEM[("Small dedicated memory")]
        DSP <--> DMEM
    end

    subgraph IOC["I/O chip"]
        IO["Open RISC-V core + DMA"]
    end

    IOMMU <-.->|"custom link 16 to 32 GB/s (proposed)"| GPU
    IOMMU <-.->|"custom link, under 1 GB/s (proposed)"| DSP
    IOMMU <-->|"point-to-point link 8 to 16 GB/s"| IO
    DSP <-.->|"audio (proposed)"| GPU

    GPU --> DP["DisplayPort output"]
    DSP --> DAC["8-channel DAC<br/>2.0 to 5.1 jacks"]
    IO --> NVME["3 × M.2 NVMe PCIe x4"]
    IO --> USB["Fast USB"]
    IO --> ETH["Ethernet RJ45<br/>firmware-free PHY"]
    IO -.-> WIFI["M.2 Wi-Fi (proposed choice)"]
    IO --> BT["Bluetooth"]

    NOPCI["No PCI/PCIe expansion slots (ADR-014)"]
```

## How to read it

* **Solid lines**: choices accepted in the ADRs (Microwatt CPU, ADR-012; GPU and DSP as separate chips with dedicated memory, ADR-006; Vortex GPU, ADR-010; PULP DSP, ADR-017; Ethernet, ADR-007; IOMMU, ADR-015; no expansion slots, ADR-014).
* **Dotted lines**: proposals still open. The custom CPU–GPU and CPU–DSP links, the direct DSP–GPU audio link and the Wi-Fi choice are not decided.
* **Bandwidths**: orders of magnitude per direction, for the future fast chip; they still need confirming by the chip-to-chip link study. The first chip (130 nm, no SerDes) will be slower.
* **IOMMU**: all DMA from the GPU, the DSP and the I/O chip goes through it, to confine the tolerated closed components (SSDs, Wi-Fi).

See also the detailed study [Motherboard architecture](board-architecture.md).
