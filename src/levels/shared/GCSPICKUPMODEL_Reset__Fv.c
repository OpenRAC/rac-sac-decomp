/* GCSPICKUPMODEL_Reset__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets both pickup-model troupes in the global pickup model state.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_128998.c.
 */

extern char g_gcspickupmodel[];
extern void GCSPICKUPMODEL_ResetTroupe__FP21GCSPICKUPMODEL_Troupe(char *troupe);

void GCSPICKUPMODEL_Reset__Fv(void)
{
    char *p;
    int i;

    p = g_gcspickupmodel;
    i = 0;
    do {
        i++;
        GCSPICKUPMODEL_ResetTroupe__FP21GCSPICKUPMODEL_Troupe(p);
        p += 0x3C;
    } while (i != 2);
}
