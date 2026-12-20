/* BOLTACTOR_Update__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the bolt actor grid when its active flag is set.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_154BE0.c.
 */

extern unsigned char g_boltActor[];
extern int BOLTACTOR_GridUpdate__FPC4VEC3(const void *pos);

void BOLTACTOR_Update__Fv(void)
{
    unsigned char *self = g_boltActor;

    if (self[0x289] != 0)
        self[0x2A4] = BOLTACTOR_GridUpdate__FPC4VEC3(self + 0x28C);
}
