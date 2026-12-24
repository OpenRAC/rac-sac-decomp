/* ExpatBits_Create__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows an expat to bits: emits the smoke at its centre, throws the shrapnel
 * pieces and gives every emitted piece smoke of its own size.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct ApeGeomDef ApeGeomDef;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct BoundingSphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} BoundingSphere;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *models;           /* 0x20 */
    char pad_24[4];
    int count;                      /* 0x28 */
} LWSHRAPNEL_Group;

extern LWSHRAPNEL_Group D_L10_003B5880;

extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *position, float size);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *position, float size);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group,
    const Moby *moby, const VEC3 **positions);
extern const BoundingSphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *model, const ApeGeomDef *geometry);

void ExpatBits_Create__FP4Moby(Moby *moby)
{
    const VEC3 *positions[16];
    int i;

    BREAKABLE_EmitSmokeCenter__FPC4VEC3f(&moby->pos, 0.5f);
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L10_003B5880, moby, positions);
    for (i = 0; i < D_L10_003B5880.count; i++) {
        const VEC3 *position = positions[i];

        if (position != 0)
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(position,
                LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
                    &D_L10_003B5880.models[i], 0)->radius);
    }
}
