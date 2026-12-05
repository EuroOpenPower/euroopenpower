# Schéma d'intégration simplifié de la carte

*English version: [integration-diagram.md](integration-diagram.md).*

**Statut : étude, pas une décision.** Ce schéma montre la mise en place visée à ce jour (décembre 2026). Les décisions font foi : voir [`docs/decisions/`](../decisions/README.md).

```mermaid
flowchart TB
    DRAM[("DRAM système")]
    FLASH[("Flash SPI de démarrage")]

    subgraph SOC["SoC CPU OpenPOWER"]
        CPU["CPU Microwatt, 8 cœurs<br/>caches L2/L3 cohérents"]
        IOMMU["IOMMU obligatoire (ADR-015)<br/>porte unique de tous les accès DMA"]
        CPU --- IOMMU
    end

    DRAM <--> CPU
    FLASH --> CPU

    subgraph GPUC["Puce GPU"]
        GPU["GPU Vortex"]
        VRAM[("VRAM dédiée")]
        GPU <--> VRAM
    end

    subgraph DSPC["Puce DSP"]
        DSP["DSP audio (PULP)"]
        DMEM[("Petite mémoire dédiée")]
        DSP <--> DMEM
    end

    subgraph IOC["Puce d'entrées-sorties"]
        IO["Cœur RISC-V ouvert + DMA"]
    end

    IOMMU <-.->|"lien maison 16 à 32 Go/s (proposé)"| GPU
    IOMMU <-.->|"lien maison, moins de 1 Go/s (proposé)"| DSP
    IOMMU <-->|"lien point à point 8 à 16 Go/s"| IO
    DSP <-.->|"audio (proposé)"| GPU

    GPU --> DP["Sortie DisplayPort"]
    DSP --> DAC["DAC 8 canaux<br/>jacks 2.0 à 5.1"]
    IO --> NVME["3 × M.2 NVMe PCIe x4"]
    IO --> USB["USB rapide"]
    IO --> ETH["Ethernet RJ45<br/>PHY sans firmware"]
    IO -.-> WIFI["Wi-Fi M.2 (choix proposé)"]
    IO --> BT["Bluetooth"]

    NOPCI["Aucun emplacement PCI/PCIe d'extension (ADR-014)"]
```

## Lecture

* **Traits pleins** : choix acceptés dans les fiches ADR (CPU Microwatt, ADR-012 ; GPU et DSP en puces séparées avec mémoire dédiée, ADR-006 ; GPU Vortex, ADR-010 ; DSP PULP, ADR-017 ; Ethernet, ADR-007 ; IOMMU, ADR-015 ; pas d'emplacement d'extension, ADR-014).
* **Pointillés** : propositions encore ouvertes. Les liens maison CPU–GPU et CPU–DSP, le lien direct DSP–GPU pour l'audio et le choix du Wi-Fi ne sont pas décidés.
* **Débits** : ordres de grandeur par sens, pour la future puce rapide ; ils restent à confirmer par l'étude du lien entre puces. La première puce (130 nm, sans SerDes) aura des débits plus faibles.
* **IOMMU** : tous les accès DMA du GPU, du DSP et de la puce d'entrées-sorties passent par elle, pour confiner les composants fermés tolérés (SSD, Wi-Fi).

Voir aussi l'étude détaillée [Architecture de la carte mère](architecture-carte.md).
