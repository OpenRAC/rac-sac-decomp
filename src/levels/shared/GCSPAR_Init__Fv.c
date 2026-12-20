/* GCSPAR_Init__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two sound handles in the global GCS parameter block, then
 * refreshes the configuration.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_135CC0.c.
 */

extern char g_gcspar[];
extern void GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(void *handle);
extern void GCSPAR_RefreshConfig__Fv(void);

void GCSPAR_Init__Fv(void)
{
    char *base = g_gcspar;

    GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(base);
    GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(base + 0x10);
    GCSPAR_RefreshConfig__Fv();
}
