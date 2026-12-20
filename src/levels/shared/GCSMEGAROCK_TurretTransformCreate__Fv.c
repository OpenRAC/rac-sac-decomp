/* GCSMEGAROCK_TurretTransformCreate__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the megarock turret transform from its static descriptors.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_105750.c.
 */

extern char D_L24_0035B958[];
extern char D_L24_0025BC68[];
extern char D_L24_003A4A98[];
extern char D_L24_003A4FA0[];
extern char D_L24_0025BBA0[];

extern void GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3(
    void *transform, const void *form, int count, void *model, void *table, void *state, const void *vec);

void GCSMEGAROCK_TurretTransformCreate__Fv(void)
{
    GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3(
        D_L24_0035B958, D_L24_0025BC68, 4, D_L24_003A4A98, D_L24_003A4A98 + 0x1C,
        D_L24_003A4FA0, D_L24_0025BBA0);
}
