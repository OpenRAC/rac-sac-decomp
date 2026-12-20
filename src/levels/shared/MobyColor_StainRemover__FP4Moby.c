/* MobyColor_StainRemover__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the color table for the first entry keyed by the given object and clears
 * its value and flag byte; stops at the first match.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_118538.c.
 */
struct Moby;

typedef struct {
    void *key;             /* 0x00 */
    int value;             /* 0x04 */
    char pad08[6];         /* 0x08 */
    unsigned char flag_0E; /* 0x0E */
    char pad0F;            /* 0x0F */
} StainEntry;

extern StainEntry D_L01_003B2F80[];
extern unsigned int D_L01_0026CDCC;

void MobyColor_StainRemover__FP4Moby(struct Moby *moby)
{
    unsigned int i;

    for (i = 0; i < D_L01_0026CDCC; i++) {
        if (D_L01_003B2F80[i].key == moby) {
            D_L01_003B2F80[i].flag_0E = 0;
            D_L01_003B2F80[i].value = 0;
            return;
        }
    }
}
