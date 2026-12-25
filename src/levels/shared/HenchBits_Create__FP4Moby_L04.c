/* HenchBits_Create__FP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks a henchman into pieces: a smoke puff at its centre, the shrapnel
 * group, and a puff at every piece, sized by the piece's bounding sphere.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct BoundingSphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} BoundingSphere;

typedef struct Moby {
    char pad_00[0x14];
    float scale;                    /* 0x14 */
    char pad_18[0x18];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *models;           /* 0x20 */
    int unk_24;
    int count;                      /* 0x28 */
} LWSHRAPNEL_Group;

extern LWSHRAPNEL_Group D_L04_003D2778;

extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *pos, float size);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float size);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group,
                                                                     const Moby *moby,
                                                                     const VEC3 **pieces);
extern const BoundingSphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *model, const void *geom);

void HenchBits_Create__FP4Moby(Moby *self)
{
    const VEC3 *pieces[16];
    float scale = self->scale;
    int i;

    BREAKABLE_EmitSmokeCenter__FPC4VEC3f(&self->pos, scale * 0.5f);
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L04_003D2778, self, pieces);
    for (i = 0; i < D_L04_003D2778.count; i++) {
        const VEC3 *piece = pieces[i];

        if (piece != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                piece, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
                           &D_L04_003D2778.models[i], 0)->radius * scale);
        }
    }
}
