/* Lvl04BarrelHolder_Asplode__FP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the barrel holder apart: smoke at its centre, shrapnel, and a puff of
 * smoke for each piece, sized by the piece.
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

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct ApeGeomDef ApeGeomDef;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *models;           /* 0x20 */
    char pad_24[4];
    int count;                      /* 0x28 */
} LWSHRAPNEL_Group;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x1E];
    int flags;                      /* 0x64 */
} Moby;

extern LWSHRAPNEL_Group D_L10_003B60B0;
extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *position, float radius);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *position, float radius);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **positions);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *model, const ApeGeomDef *geom);

void Lvl04BarrelHolder_Asplode__FP4Moby(Moby *self)
{
    const VEC3 *positions[16];
    int i;

    self->mode = 1;
    self->flags &= ~0x10;
    BREAKABLE_EmitSmokeCenter__FPC4VEC3f((const VEC3 *)&self->matrix.pos, 0.5f);
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L10_003B60B0, self, positions);
    for (i = 0; i < D_L10_003B60B0.count; i++) {
        const VEC3 *position = positions[i];

        if (position != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(position,
                LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&D_L10_003B60B0.models[i], 0)->w);
        }
    }
}
