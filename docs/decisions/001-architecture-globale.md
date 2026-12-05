# ADR-001 : Choix de l'architecture globale (OpenPOWER 64-bit, coprocesseurs dédiés et mémoire partagée)

* **Date :** 2026-12-04
* **Statut :** Accepté ; point 1 (cœur de départ IBM A2O) remplacé par ADR-012 (Microwatt)
* **Auteur(s) :** Xavier Bertaux (@bertauxx72), fondateur du projet

## 1. Contexte et problème posé
L'industrie actuelle se concentre sur les serveurs IA, RISC-V souffre d'extensions propriétaires fragmentées, et les PC monolithiques modernes ont perdu le déterminisme temps réel audio/vidéo sous forte charge CPU.

## 2. Décision retenue
1. **CPU Principal :** Cluster multicœur 64-bit Little-Endian (`ppc64le`) basé sur **IBM A2O**, conforme **Power ISA 3.1 LCS** (avec VSX), visant 3 GHz en ASIC.
2. **Sous-système Sonore (DSP dédié) :** Cœur **Microwatt** isolé + accélérateurs MAC/FFT + interfaces I2S/TDM/MIDI + **SRAM Dual-Port (*Audio Chip RAM*)**.
3. **Sous-système Graphique (GPU intégré) :** Architecture **Vortex** (Mesa/Vulkan) avec **Video Chip RAM (VRAM)** dédiée.
4. **Interconnexion & Mémoire Partagée :** Bus **TileLink / Wishbone** avec accès direct du CPU dans les mémoires vidéo et audio régulé par un arbitre QoS matériel.
