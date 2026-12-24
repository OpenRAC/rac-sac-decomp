/* Lvl04EggSupport_Asplode__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the egg support up: a smoke cloud at its centre, its shrapnel, and smoke
 * at each piece in proportion to the size of the piece.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *models;           /* 0x20 */
    char pad_24[4];
    int count;                      /* 0x28 */
} LWSHRAPNEL_Group;

struct ApeGeomDef;

extern LWSHRAPNEL_Group D_L10_003B60E8;

extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *pos, float size);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float size);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(
    LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **positions);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *model, const struct ApeGeomDef *def);

void Lvl04EggSupport_Asplode__FP4Moby(Moby *self)
{
    const VEC3 *positions[16];
    int i;

    BREAKABLE_EmitSmokeCenter__FPC4VEC3f(&self->pos, 0.5f);
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L10_003B60E8, self, positions);
    for (i = 0; i < D_L10_003B60E8.count; i++) {
        const VEC3 *pos = positions[i];

        if (pos != 0)
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                pos, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
                         &D_L10_003B60E8.models[i], 0)->w);
    }
}
