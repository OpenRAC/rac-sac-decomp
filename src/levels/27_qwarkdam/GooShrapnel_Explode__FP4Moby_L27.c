/* GooShrapnel_Explode__FP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the moby into its shrapnel pieces, with smoke on each piece when the
 * form asks for it, spawns a goo splash at itself and destroys it. The
 * matrix copy that receives the target point is not used afterwards.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    void *type;                         /* 0x40 */
    unsigned char form;                 /* 0x44 */
    unsigned char mode;                 /* 0x45 */
} Moby;

typedef struct ShrapnelPiece {
    char pad_00[0x34];
} ShrapnelPiece;

typedef struct ShrapnelGroup {
    char pad_00[0x20];
    ShrapnelPiece *pieces;              /* 0x20 */
    const void *emitter;                /* 0x24 */
    int numPieces;                      /* 0x28 */
    char pad_2C[0x8];
} ShrapnelGroup;

typedef struct GooShrapnelConfig {
    int unk_00;
    void *shrapnel;                     /* 0x04 */
    unsigned char smoke;                /* 0x08 */
} GooShrapnelConfig;

typedef struct GooSplashConfig {
    char pad_00[0x18];
} GooSplashConfig;

extern ShrapnelGroup D_L27_00342598[];
extern GooShrapnelConfig *D_L27_00342668[];
extern GooSplashConfig D_L27_00243190[];

extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(ShrapnelGroup *group, const Moby *moby, const VEC3 **positions);
extern VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const void *model, const void *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *position, float radius);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *out, int a, int b);
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(MATRIX4 *mtx, const GooSplashConfig *config);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int flag);

static __inline__ void SetRow(VEC4 *row, float x, float y, float z, float w)
{
    row->x = x;
    row->y = y;
    row->z = z;
    row->w = w;
}

static __inline__ void SetMatrix(MATRIX4 *m, float m20, float m21, float m22, float m23,
                                 float m00, float m01, float m02, float m03,
                                 float m10, float m11, float m12, float m13,
                                 float m30, float m31, float m32, float m33)
{
    SetRow(&m->row[2], m20, m21, m22, m23);
    SetRow(&m->row[0], m00, m01, m02, m03);
    SetRow(&m->row[1], m10, m11, m12, m13);
    SetRow(&m->row[3], m30, m31, m32, m33);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    SetMatrix(out, in->row[2].x, in->row[2].y, in->row[2].z, in->row[2].w,
              in->row[0].x, in->row[0].y, in->row[0].z, in->row[0].w,
              in->row[1].x, in->row[1].y, in->row[1].z, in->row[1].w,
              in->row[3].x, in->row[3].y, in->row[3].z, in->row[3].w);
}

void GooShrapnel_Explode__FP4Moby(Moby *moby)
{
    const VEC3 *positions[16];
    MATRIX4 mtx;
    ShrapnelGroup *group = &D_L27_00342598[moby->form];

    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(group, moby, positions);
    if (D_L27_00342668[moby->form]->smoke) {
        int i;

        for (i = 0; i < group->numPieces; i++) {
            const VEC3 *position = positions[i];

            if (position != 0) {
                BREAKABLE_EmitSmokePiece__FPC4VEC3f(position, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&group->pieces[i], 0)->w);
            }
        }
    }
    CopyMatrix(&mtx, &moby->matrix);
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(moby, &mtx.row[3], 0, 1);
    GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(&moby->matrix, &D_L27_00243190[moby->mode]);
    MOBY_DestroyMobyCompletely__FP4Mobyb(moby, 1);
}
