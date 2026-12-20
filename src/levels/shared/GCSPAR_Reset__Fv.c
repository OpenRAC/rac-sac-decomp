/* GCSPAR_Reset__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the two sound handles in the global GCS parameter block.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSPAR_Init__Fv.c.
 */

extern char g_gcspar[];
extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(void *handle);

void GCSPAR_Reset__Fv(void)
{
    char *base = g_gcspar;

    GCSSOUND_Stop__FP15GCSSOUND_Handle(base);
    GCSSOUND_Stop__FP15GCSSOUND_Handle(base + 0x10);
}
