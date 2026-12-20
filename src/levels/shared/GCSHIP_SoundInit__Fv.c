/* GCSHIP_SoundInit__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two sound handles in the GCS ship sound block.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSPAR_Init__Fv.c.
 */

extern char D_L24_003A5C2C[];
extern void GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(void *handle);

void GCSHIP_SoundInit__Fv(void)
{
    char *base = D_L24_003A5C2C;

    GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(base);
    GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(base + 0x10);
}
