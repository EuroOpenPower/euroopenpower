#include <stdint.h>
#include <stdio.h>

/* Exemple conceptuel d'ecriture directe dans l'Audio Chip RAM (voir docs/memory-map.md) */
#define AUDIO_CHIP_RAM_BASE 0x000500000000ULL

int main(void) {
    printf("OpenPOWER Creative Workstation - Test conceptuel Audio Chip RAM (ppc64le)\n");
    printf("Adresse physique cible : 0x%012llX\n", (unsigned long long)AUDIO_CHIP_RAM_BASE);
    return 0;
}
