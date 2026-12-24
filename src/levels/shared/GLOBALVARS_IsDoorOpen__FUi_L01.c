/* GLOBALVARS_IsDoorOpen__FUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans a 64-entry table of door ids and reports whether the given id is
 * present.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_114718.c.
 */

extern unsigned int D_L01_002535B8[];

int GLOBALVARS_IsDoorOpen__FUi(unsigned int door)
{
    unsigned int i;
    unsigned int *p;

    p = D_L01_002535B8;
    for (i = 0; i < 0x40; i++) {
        if (door == *p)
            return 1;
        p++;
    }
    return 0;
}
