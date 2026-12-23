/* Lvl07CraneClaw_Term__FP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the claw into smoking shrapnel, unless flag 0x200000 says that it is
 * removed quietly.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x28];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct ApeGeomDef ApeGeomDef;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

/* The pieces a broken object falls into. */
typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *models;           /* 0x20 */
    char pad_24[4];
    int count;                      /* 0x28 */
} LWSHRAPNEL_Group;

extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *pos, float radius);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group, const Moby *moby,
                                                                     const VEC3 **positions);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *model,
                                                                                    const ApeGeomDef *geom);

extern LWSHRAPNEL_Group D_L19_003C0E58;


void Lvl07CraneClaw_Term__FP4Moby(Moby *self)
{
    const VEC3 *positions[16];
    int i;

    if (!(self->flags & 0x200000)) {
        BREAKABLE_EmitSmokeCenter__FPC4VEC3f(&self->pos, 0.5f);
        LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L19_003C0E58, self, positions);
        for (i = 0; i < D_L19_003C0E58.count; i++) {
            const VEC3 *pos = positions[i];

            if (pos != 0) {
                BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                    pos, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&D_L19_003C0E58.models[i], 0)->w);
            }
        }
    }
}
