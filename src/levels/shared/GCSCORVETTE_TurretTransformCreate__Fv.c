/* GCSCORVETTE_TurretTransformCreate__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the corvette turret transform from its model, form and anim data.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_105750.c.
 */

extern char D_L24_003597A8[];
extern char D_L24_0025B050[];
extern char D_L24_003A43D0[];
extern char D_L24_003A47A0[];
extern char D_L24_0025AF88[];

extern void GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3(
    void *transform, const void *form, int count, void *model, void *anim_table,
    void *anim_state, const void *pos);

void GCSCORVETTE_TurretTransformCreate__Fv(void)
{
    GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3(
        D_L24_003597A8, D_L24_0025B050, 8, D_L24_003A43D0, D_L24_003A43D0 + 0x1C,
        D_L24_003A47A0, D_L24_0025AF88);
}
