/* GCSMAXI_TurretTransformCreate__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the maxi turret transform from its static descriptors, the model
 * file, animation table and state records.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_105750.c.
 */

extern void GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3(
    char *, char *, int, char *, char *, char *, char *);

extern char D_L24_0035B0C8[];
extern char D_L24_0025B8D0[];
extern char D_L24_003A4890[];
extern char D_L24_003A4A58[];
extern char D_L24_0025B870[];

void GCSMAXI_TurretTransformCreate__Fv(void)
{
    GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3(
        D_L24_0035B0C8, D_L24_0025B8D0, 3, D_L24_003A4890, D_L24_003A4890 + 0x1C,
        D_L24_003A4A58, D_L24_0025B870);
}
