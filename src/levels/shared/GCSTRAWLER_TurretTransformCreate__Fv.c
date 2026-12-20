/* GCSTRAWLER_TurretTransformCreate__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the strawler turret transform from its static model, animation and
 * state descriptors, passing a sub-block of the transform table (offset 0x1C
 * past the table base) as the fifth argument group.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_105750.c.
 */

extern char D_L24_0035C778[];
extern char D_L24_0025C278[];
extern char D_L24_003A5060[];
extern char D_L24_003A53C8[];
extern char D_L24_0025C208[];
extern void GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3(
    void *a, void *b, int count, void *c, void *d, void *e, void *f);

void GCSTRAWLER_TurretTransformCreate__Fv(void)
{
    GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3(
        D_L24_0035C778, D_L24_0025C278, 3, D_L24_003A5060, D_L24_003A5060 + 0x1C,
        D_L24_003A53C8, D_L24_0025C208);
}
