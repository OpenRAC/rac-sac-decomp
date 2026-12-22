/* GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3 -- 924 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the joint rig of every turret of an enemy. The base and barrel frames come
 * from the model's bones in the starting animation state, moved by an offset; the
 * two aiming frames come from the angles of the turret's form, with one axis
 * mirrored when the form asks for it. The rig keeps those frames, their inverses
 * and the products that aiming needs.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

typedef struct GCSENEMY_TurretTransform {
    MATRIX43 base;                  /* 0x000 */
    MATRIX43 baseInverse;           /* 0x030 */
    MATRIX43 barrel;                /* 0x060 */
    MATRIX43 barrelInverse;         /* 0x090 */
    MATRIX43 baseToBarrel;          /* 0x0C0 */
    MATRIX43 baseInverseToYaw;      /* 0x0F0 */
    MATRIX43 yawToBarrel;           /* 0x120 */
    MATRIX43 yawToPitch;            /* 0x150 */
    MATRIX43 yaw;                   /* 0x180 */
    MATRIX43 yawInverse;            /* 0x1B0 */
    MATRIX43 pitch;                 /* 0x1E0 */
    MATRIX43 pitchInverse;          /* 0x210 */
    QUAT pitchRotation;             /* 0x240 */
} GCSENEMY_TurretTransform;

typedef struct AimFrameForm {
    float yaw;                      /* 0x00 */
    float pitch;                    /* 0x04 */
    float roll;                     /* 0x08 */
    int mirroredAxis;               /* 0x0C */
} AimFrameForm;

typedef struct GCSENEMY_TurretForm {
    char pad_00[4];
    int baseBone;                   /* 0x04 */
    int barrelBone;                 /* 0x08 */
    char pad_0C[4];
    AimFrameForm yaw;               /* 0x10 */
    AimFrameForm pitch;             /* 0x20 */
    char pad_30[0x9C];
} GCSENEMY_TurretForm;

typedef struct LWMODEL_File {
    char pad_00[0x10];
    struct ApeGeomInstance *instance;   /* 0x10 */
} LWMODEL_File;

typedef struct LWANIM_Context {
    struct LWANIM_Instance *instance;   /* 0x00 */
    char pad_04[0x5C];
} LWANIM_Context;

struct LWANIM_Table;
struct LWANIM_State;
struct GDE_SkeletonInfo;
struct GDE_BoneComponents;
extern const struct GDE_BoneComponents boneComponents;
extern void LWANIM_ContextCreate__FP14LWANIM_Context(LWANIM_Context *context);

extern void LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(
    struct LWANIM_Table *table, LWANIM_Context *context, struct LWANIM_State *state, float time,
    float rate);

extern void LWANIM_InstanceAnimateBegin__FP15LWANIM_Instance(struct LWANIM_Instance *instance);
extern void LWANIM_InstanceAnimate__FP15LWANIM_Instance(struct LWANIM_Instance *instance);
extern void LWANIM_InstanceAnimateEnd__FP15LWANIM_Instance(struct LWANIM_Instance *instance);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *model, int index);
extern void VEC_SetIdentity__FP8MATRIX43(MATRIX43 *matrix);

extern void LWANIM_GetBoneToLocalMatrix__FP8MATRIX43PC16GDE_SkeletonInfoPC18GDE_BoneComponentsiP15ApeGeomInstance(
    MATRIX43 *matrix, const struct GDE_SkeletonInfo *skeleton,
    const struct GDE_BoneComponents *components, int bone, struct ApeGeomInstance *instance);

extern void MatrixMulAssign__FP8MATRIX4317MatrixOpScaleEnumfff(MATRIX43 *matrix, int scaleOp,
                                                               float x, float y, float z);

extern void VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4318HintInvertibleEnum(MATRIX43 *out,
                                                                        const MATRIX43 *in,
                                                                        int hint);

extern void VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum(MATRIX43 *out,
                                                                         const MATRIX43 *in,
                                                                         int hint);

extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a,
                                                const MATRIX43 *b);

extern void VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(VEC3 *right, VEC3 *up, VEC3 *forward,
                                                       float yaw, float pitch, float roll);

extern void Quat_ConvertFromMatrix__FP4QUATPC8MATRIX43(QUAT *out, const MATRIX43 *in);

static __inline__ void SetZero(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void Translate(MATRIX43 *matrix, const VEC3 *offset)
{
    float x = offset->x;
    float y = offset->y;
    float z = offset->z;

    matrix->row[3].x += x;
    matrix->row[3].y += y;
    matrix->row[3].z += z;
}

static __inline__ void MakeBoneFrame(MATRIX43 *frame, MATRIX43 *inverse, int bone,
                                     const LWMODEL_File *model, float scale, const VEC3 *offset)
{
    if (bone != -1) {
        LWANIM_GetBoneToLocalMatrix__FP8MATRIX43PC16GDE_SkeletonInfoPC18GDE_BoneComponentsiP15ApeGeomInstance(
            frame, 0, &boneComponents, bone, model->instance);
        MatrixMulAssign__FP8MATRIX4317MatrixOpScaleEnumfff(frame, 0, scale, scale, scale);
        Translate(frame, offset);
        VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4318HintInvertibleEnum(inverse, frame, 0);
    }
}

void GCSENEMY_TurretTransformCreate__FP24GCSENEMY_TurretTransformPC19GCSENEMY_TurretFormiPC12LWMODEL_FileP12LWANIM_TableP12LWANIM_StatePC4VEC3(
    GCSENEMY_TurretTransform *transforms, const GCSENEMY_TurretForm *forms, int count,
    const LWMODEL_File *model, struct LWANIM_Table *table, struct LWANIM_State *state,
    const VEC3 *offset)
{
    LWANIM_Context context;
    struct LWANIM_Instance *instance;
    float scale;
    int i;

    LWANIM_ContextCreate__FP14LWANIM_Context(&context);
    LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(
        table, &context, state, 0.0f, 1.0f);
    instance = context.instance;
    LWANIM_InstanceAnimateBegin__FP15LWANIM_Instance(instance);
    LWANIM_InstanceAnimate__FP15LWANIM_Instance(instance);
    scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(model, 0);
    for (i = 0; i < count; i++) {
        GCSENEMY_TurretTransform *t = &transforms[i];
        const GCSENEMY_TurretForm *form = &forms[i];

        VEC_SetIdentity__FP8MATRIX43(&t->base);
        VEC_SetIdentity__FP8MATRIX43(&t->baseInverse);
        VEC_SetIdentity__FP8MATRIX43(&t->barrel);
        VEC_SetIdentity__FP8MATRIX43(&t->barrelInverse);
        MakeBoneFrame(&t->base, &t->baseInverse, form->baseBone, model, scale, offset);
        MakeBoneFrame(&t->barrel, &t->barrelInverse, form->barrelBone, model, scale, offset);
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&t->baseToBarrel, &t->base, &t->barrelInverse);
        VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(&t->yaw.row[0], &t->yaw.row[1],
                                                   &t->yaw.row[2], form->yaw.yaw,
                                                   form->yaw.pitch, form->yaw.roll);
        SetZero(&t->yaw.row[3]);
        if (form->yaw.mirroredAxis != -1)
            Negate(&t->yaw.row[form->yaw.mirroredAxis]);
        VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum(&t->yawInverse, &t->yaw, 0);
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&t->baseInverseToYaw, &t->baseInverse, &t->yawInverse);
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&t->yawToBarrel, &t->yaw, &t->baseToBarrel);
        VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(&t->pitch.row[0], &t->pitch.row[1],
                                                   &t->pitch.row[2], form->pitch.yaw,
                                                   form->pitch.pitch, form->pitch.roll);
        SetZero(&t->pitch.row[3]);
        if (form->pitch.mirroredAxis != -1)
            Negate(&t->pitch.row[form->pitch.mirroredAxis]);
        VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum(&t->pitchInverse, &t->pitch,
                                                                     0);
        Quat_ConvertFromMatrix__FP4QUATPC8MATRIX43(&t->pitchRotation, &t->pitch);
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&t->yawToPitch, &t->yawToBarrel, &t->pitchInverse);
    }
    LWANIM_InstanceAnimateEnd__FP15LWANIM_Instance(instance);
}
