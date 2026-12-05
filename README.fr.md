# Manifeste : Pour le retour de l'ordinateur personnel ouvert, déterministe et créatif

## Le constat
L'industrie actuelle des semi-conducteurs concentre ses efforts sur les serveurs IA, délaissant les stations de travail grand public et créatives. Par ailleurs, l'écosystème RISC-V souffre d'extensions propriétaires fragmentées, tandis que les PC monolithiques modernes ont perdu le déterminisme matériel (une compilation `make -j16` suffit à provoquer des décrochages audio).

## Notre vision : une station de travail OpenPOWER moderne
* **CPU OpenPOWER 64-bit (`ppc64le`) :** Cluster multicœur *Out-of-Order* partant du cœur libre **Microwatt** pour la première puce, avec un cœur *Out-of-Order* conçu en parallèle (voir ADR-012), visant la conformité Power ISA 3.1 LCS (avec unités vectorielles VSX) et 3 GHz en ASIC.
* **DSP Audio matériel dédié :** Inspiré du Motorola DSP56000, isolé du bus principal (cœurs RISC-V ouverts **PULP** avec extensions DSP Xpulp, ADR-017, + accélérateurs MAC/FFT + SRAM dédiée *Audio Chip RAM*) pour une latence < 1 ms sans décrochage.
* **GPU intégré avec mémoire partagée « Chip RAM » :** Basé sur **Vortex** (Mesa/Vulkan), soudé sur la carte mère avec sa VRAM directement adressable par le CPU.
* **Approche modulaire (Carte Mère + SOM) et fabrication à la commande (*Build-to-Order*).**

## La carte en un coup d'œil
Schéma d'intégration simplifié, tel que le projet le voit aujourd'hui. Les pointillés sont des propositions encore ouvertes ; légende et détails dans [`docs/studies/schema-integration.md`](docs/studies/schema-integration.md).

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

Consultez `CONTRIBUTING.md`, `docs/memory-map.md` et `docs/decisions/` pour rejoindre le collectif.

## Appel à contributeurs
Nous cherchons des bénévoles : pourquoi ce projet, quels profils et quels bons premiers chantiers, tout est dans [`docs/outreach/appel-contributeurs.md`](docs/outreach/appel-contributeurs.md). Voir ensuite `CONTRIBUTING.md`, `docs/memory-map.md` et `docs/decisions/`.

## Démarrer

Un seul clone suffit : les cœurs externes (Microwatt, Vortex, A2O, PULPissimo) ne sont pas des sous-modules Git mais des bibliothèques [FuseSoC](https://github.com/olofk/fusesoc), récupérées aux commits figés dans [`fusesoc.conf`](fusesoc.conf) (voir ADR-013).

```sh
# 1. Cloner ce dépôt (il utilise SHA-256 : prendre un Git récent, testé avec la 2.43)
git clone https://github.com/EuroOpenPower/euroopenpower.git
cd euroopenpower

# 2. Installer FuseSoC (>= 2.0 ; testé avec la 2.4.7), de préférence dans un environnement virtuel
python3 -m venv .venv && . .venv/bin/activate
pip install fusesoc

# 3. Récupérer les cœurs figés (Microwatt, Vortex, A2O, PULPissimo) dans fusesoc_libraries/ (depuis la racine du dépôt)
fusesoc library update

# 4. Facultatif : dépendances propres à Vortex (FPU, simulateurs), seulement pour construire ou simuler Vortex
git -C fusesoc_libraries/vortex submodule update --init --recursive
```

Le dossier `fusesoc_libraries/` est ignoré par Git. Licences de ces dépendances : [`NOTICE.md`](NOTICE.md) et [`docs/studies/licences-dependances-vortex.md`](docs/studies/licences-dependances-vortex.md). Pour changer une version figée, modifier `sync-version` dans `fusesoc.conf` par une pull request.

### Dépannage

* **Python trop récent (par exemple Fedora 45 avec Python 3.15) :** `pip install fusesoc` réussit, mais `fusesoc library update` échoue avec des erreurs Python. Utiliser Python 3.12 dans un environnement virtuel (solution qui a fonctionné sur Fedora 45 ; FuseSoC 2.4.7 a aussi été testé avec Python 3.13) :
  ```sh
  sudo dnf install python3.12            # Debian/Ubuntu : sudo apt install python3.12-venv (si disponible)
  python3.12 -m venv ~/.venv-eop
  source ~/.venv-eop/bin/activate
  pip install fusesoc
  fusesoc library update
  ```
* **Seul Microwatt est récupéré :** le clone date d'avant l'ajout de Vortex et d'A2O dans `fusesoc.conf`. Le mettre à jour d'abord avec `git pull`, puis relancer `fusesoc library update`.

### Windows

**Recommandé : WSL2 avec Ubuntu.** Toute la chaîne d'outils (FuseSoC, GHDL, Verilator, Yosys, cocotb) est pensée pour Linux. Dans PowerShell (en administrateur) : `wsl --install -d Ubuntu`, redémarrer, ouvrir « Ubuntu », puis suivre les étapes ci-dessus sans changement (d'abord `sudo apt install git python3-venv` si besoin). Travailler dans le système de fichiers Linux (`~/`), pas sous `/mnt/c/`, beaucoup plus lent.

**Sans WSL (FuseSoC seulement) :** installer Python depuis [python.org](https://www.python.org/downloads/windows/) en cochant « Add python.exe to PATH », et un [Git for Windows](https://git-scm.com/download/win) récent. Puis, dans PowerShell :

```powershell
git clone https://github.com/EuroOpenPower/euroopenpower.git
cd euroopenpower
py -m venv .venv
.venv\Scripts\Activate.ps1      # en cas de refus : Set-ExecutionPolicy -Scope CurrentUser RemoteSigned
py -m pip install fusesoc
fusesoc library update
```

Le shell Git Bash (MinGW64) fonctionne aussi. Ces étapes Windows n'ont pas encore été testées par le projet ; merci de signaler tout problème.

## Licences
* **Matériel** (RTL des puces, schémas, circuits imprimés) : **CERN-OHL-S-2.0**. La CERN-OHL-P, permissive, est exclue.
* **Firmwares, chargeurs d'amorçage et outils** : **GPL-3.0-or-later**. Pilotes du noyau Linux : GPL-2.0 comme l'impose le noyau ; pilotes Mesa : MIT.
* **Cœurs tiers** conservés sous leur licence d'origine : Microwatt sous CC-BY-4.0, IBM A2O/A2I sous Apache-2.0 modifiée par IBM, Vortex sous Apache-2.0.

Voir `LICENSE`, `LICENSES/`, `NOTICE.md` et la fiche de décision ADR-009 dans `docs/decisions/`.
