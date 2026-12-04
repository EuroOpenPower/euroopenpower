# Cartographie Mémoire Physique (64-bit Little-Endian `ppc64le`)

Inspirée de l'architecture Amiga (*Fast RAM* + *Chip RAM*), l'espace d'adressage physique linéaire permet au CPU OpenPOWER d'accéder directement aux mémoires dédiées du GPU et du DSP sans copie intermédiaire.

| Plage d'adresses (Hex) | Taille | Nom du bloc | Bus | Accès & Priorité (QoS) |
| :--- | :--- | :--- | :--- | :--- |
| `0x0000_0000_0000` - `0x0003_FFFF_FFFF` | 16 Go | **Fast RAM (DDR4/DDR5)** | TileLink | Exclusif CPU A2O (OS, apps) |
| `0x0004_0000_0000` - `0x0004_FFFF_FFFF` | 4 Go | **Video Chip RAM (VRAM)** | TileLink | P1: Balayage vidéo / P2: GPU Vortex / P3: CPU |
| `0x0005_0000_0000` - `0x0005_00FF_FFFF` | 16 Mo | **Audio Chip RAM (SRAM)** | Wishbone | Dual-Port (DSP Audio & CPU simultanés) |
| `0x0006_0000_0000` - `0x0006_000F_FFFF` | 1 Mo | **Registres Périphériques** | Wishbone | Contrôleurs I2S, MIDI, UART, Timers, BMC |
| `0x0008_0000_0000` - `0x000F_FFFF_FFFF` | 32 Go | **Fenêtre PCIe (Optionnelle)**| AXI/PCIe | Extensions externes (NVMe, cartes) |
