/* ENEMYTARGET_GetTargetMoby__FUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the target object of one enemy target record.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_000200.c.
 */

typedef struct { char pad00[0x5C]; int moby; char tail[4]; } Ent;
extern Ent D_L01_0031AB40[];

int ENEMYTARGET_GetTargetMoby__FUi(int index)
{
    return D_L01_0031AB40[index].moby;
}
