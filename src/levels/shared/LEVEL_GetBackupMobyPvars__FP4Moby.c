/* LEVEL_GetBackupMobyPvars__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the word at +0x40 of the backup-table entry that corresponds to
 * the moby's position, indexed from the current uber-BOG origin.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0187D0.c
 * (same origin-relative table indexing).
 */

struct Moby;

extern char *G_UberBOG;
extern int *D_L01_0024D44C;

int LEVEL_GetBackupMobyPvars__FP4Moby(struct Moby *moby)
{
    int origin;
    char *entry;

    origin = *(int *)((char *)G_UberBOG + 0x44);
    entry = (char *)*D_L01_0024D44C + ((((int)moby - origin) >> 7) * 0x50);
    return *(int *)(entry + 0x40);
}
