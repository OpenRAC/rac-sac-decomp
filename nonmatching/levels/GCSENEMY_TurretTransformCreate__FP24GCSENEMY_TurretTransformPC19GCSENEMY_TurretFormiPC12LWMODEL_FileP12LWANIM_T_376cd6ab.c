/* GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3 -- 924 bytes. LEVEL24.REL 0x0C4480 (2 placements).
 *
 * Not a match under AGENTS.md. Profile rac5-gnu-ee-trial:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant aliases (m1,m3,m4,m6,m8,m9,m10,m11 pointers into
 * r->m[]):: nine Mat* locals each set to &r->m[k] and used once or twice.
 *
 * Builds the joint rig of a turret: for every piece it initialises its
 * matrices, applies the offset vector to the two root frames and derives
 * the two mirrored axis frames from the form definition.
 *
 * Adapted from rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_0FE440.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct V3 {
    float x, y, z;
} V3;

typedef struct Mat {
    V3 r[4];
} Mat;

typedef struct Piece {
    Mat m[12];
    float q[4];
} Piece;

typedef struct Form {
    char pad_00[4];
    int w4;
    int w8;
    char pad_0C[4];
    float f10;
    float f14;
    float f18;
    int w1C;
    float f20;
    float f24;
    float f28;
    int w2C;
    char pad_30[0xCC - 0x30];
} Form;

typedef struct Model {
    char pad_00[0x10];
    void *geom_10;
} Model;

typedef struct Context {
    void *instance_00;
    char pad_04[0x5C];
} Context;

extern char boneComponents[];

extern void LWANIM_ContextCreate__FP14LWANIM_Context(Context *ctx);
extern void LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(
    void *table, Context *ctx, void *state, float a, float b);
extern void LWANIM_InstanceAnimateBegin__FP15LWANIM_Instance(void *inst);
extern void LWANIM_InstanceAnimate__FP15LWANIM_Instance(void *inst);
extern void LWANIM_InstanceAnimateEnd__FP15LWANIM_Instance(void *inst);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const Model *model, int index);
extern void VEC_SetIdentity__FP8MATRIX43(Mat *m);
extern void LWANIM_GetBoneToLocalMatrix__FP8MATRIX43PC16GDE_SkeletonInfoPC18GDE_BoneComponentsiP15ApeGeomInstance(
    Mat *m, void *skel, char *comps, int bone, void *geom);
extern void MatrixMulAssign__FP8MATRIX4317MatrixOpScaleEnumfff(Mat *m, int op, float x, float y, float z);
extern void VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4318HintInvertibleEnum(Mat *out, Mat *m, int hint);
extern void VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum(Mat *out, Mat *m, int hint);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(Mat *out, Mat *a, Mat *b);
extern void VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(V3 *a, V3 *b, V3 *c, float x, float y, float z);
extern void Quat_ConvertFromMatrix__FP4QUATPC8MATRIX43(float *q, Mat *m);

static __inline__ void V3Zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void V3Neg(V3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

void GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3(Piece *recs, Form *defs, int n, Model *model, void *table, void *state, V3 *off)
{
    Context ctx;
    void *inst;
    float ox;
    float oy;
    float oz;
    float step;
    int i;
    Piece *r;
    Form *d;
    Mat *m1;
    Mat *m2;
    Mat *m3;
    Mat *m4;
    Mat *m6;
    Mat *m8;
    Mat *m9;
    Mat *m10;
    Mat *m11;

    LWANIM_ContextCreate__FP14LWANIM_Context(&ctx);
    LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(table, &ctx, state, 0.0f, 1.0f);
    inst = ctx.instance_00;
    LWANIM_InstanceAnimateBegin__FP15LWANIM_Instance(inst);
    LWANIM_InstanceAnimate__FP15LWANIM_Instance(inst);
    step = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(model, 0);
    for (i = 0; i < n; i++) {
        r = recs + i;
        d = defs + i;
        m1 = &r->m[1];
        m2 = &r->m[2];
        m3 = &r->m[3];
        VEC_SetIdentity__FP8MATRIX43(&r->m[0]);
        VEC_SetIdentity__FP8MATRIX43(m1);
        VEC_SetIdentity__FP8MATRIX43(m2);
        VEC_SetIdentity__FP8MATRIX43(m3);
        if (d->w4 != -1) {
            LWANIM_GetBoneToLocalMatrix__FP8MATRIX43PC16GDE_SkeletonInfoPC18GDE_BoneComponentsiP15ApeGeomInstance(
                &r->m[0], 0, boneComponents, d->w4, model->geom_10);
            MatrixMulAssign__FP8MATRIX4317MatrixOpScaleEnumfff(&r->m[0], 0, step, step, step);
            ox = off->x;
            oy = off->y;
            oz = off->z;
            r->m[0].r[3].x += ox;
            r->m[0].r[3].y += oy;
            r->m[0].r[3].z += oz;
            VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4318HintInvertibleEnum(m1, &r->m[0], 0);
        }
        if (d->w8 != -1) {
            LWANIM_GetBoneToLocalMatrix__FP8MATRIX43PC16GDE_SkeletonInfoPC18GDE_BoneComponentsiP15ApeGeomInstance(
                m2, 0, boneComponents, d->w8, model->geom_10);
            MatrixMulAssign__FP8MATRIX4317MatrixOpScaleEnumfff(m2, 0, step, step, step);
            ox = off->x;
            oy = off->y;
            oz = off->z;
            m2->r[3].x += ox;
            m2->r[3].y += oy;
            m2->r[3].z += oz;
            VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4318HintInvertibleEnum(m3, m2, 0);
        }
        m4 = &r->m[4];
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(m4, &r->m[0], m3);
        m8 = &r->m[8];
        VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(&m8->r[0], &m8->r[1], &m8->r[2], d->f10, d->f14, d->f18);
        V3Zero(&m8->r[3]);
        if (d->w1C != -1)
            V3Neg(&r->m[8].r[d->w1C]);
        m9 = &r->m[9];
        VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum(m9, m8, 0);
        m6 = &r->m[6];
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&r->m[5], m1, m9);
        m10 = &r->m[10];
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(m6, m8, m4);
        VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(&m10->r[0], &m10->r[1], &m10->r[2], d->f20, d->f24, d->f28);
        V3Zero(&m10->r[3]);
        if (d->w2C != -1)
            V3Neg(&r->m[10].r[d->w2C]);
        m11 = &r->m[11];
        VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum(m11, m10, 0);
        Quat_ConvertFromMatrix__FP4QUATPC8MATRIX43(r->q, m10);
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&r->m[7], m6, m11);
    }
    LWANIM_InstanceAnimateEnd__FP15LWANIM_Instance(inst);
}
