/* BOLTACTOR_GridGetCell__Fii -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the address of the two-byte grid cell at a column and a row.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_151368.c.
 */

struct Holder { char pad[0x2A8]; int base; char gap[0x1804]; int stride; };
extern struct Holder g_boltActor;

int BOLTACTOR_GridGetCell__Fii(int a, int b)
{
    return g_boltActor.base + (b * g_boltActor.stride + a) * 2;
}
