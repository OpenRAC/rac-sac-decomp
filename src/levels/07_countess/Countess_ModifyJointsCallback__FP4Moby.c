/* Countess_ModifyJointsCallback__FP4Moby -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the turn of the root bone into the matrix of the Countess, so that
 * the bone itself keeps a fixed rotation.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef VEC4 QUAT;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct AnimTranslator {
    char pad_00[0x60];
    unsigned char active; /* 0x60 */
    char pad_61[7];
} AnimTranslator;

typedef struct CountessState {
    int effects;               /* 0x00 */
    AnimTranslator translator; /* 0x04 */
    MATRIX4 matrix;            /* 0x6C */
    int matchedAnim;           /* 0xAC */
    int jointsAnim;            /* 0xB0 */
    int pendingAnim;           /* 0xB4 */
    VEC3 direction;            /* 0xB8 */
    float fadeTime;            /* 0xC4 */
    unsigned char unk_C8;      /* 0xC8 */
} CountessState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x58 - 0x40];
    CountessState *state; /* 0x58 */
} Moby;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x20];
    QUAT rotation; /* 0x20 */
} APEGDE_BoneComponent;

extern const VEC3 G_AtVector;
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(AnimTranslator *translator,
    Moby *moby);
extern APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby,
    unsigned int bone);
extern QUAT GetRot__20APEGDE_BoneComponent(APEGDE_BoneComponent *self);
extern void SetRot__20APEGDE_BoneComponentR4QUAT(APEGDE_BoneComponent *self, QUAT *rotation);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int normalized);
extern int GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(const VEC3 *a, const VEC3 *b);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *out, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out,
    const MATRIX4 *matrix, const MATRIX3 *rotation);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void SetRotation(QUAT *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void GetXAxis(VEC3 *out, const QUAT *q)
{
    out->x = 1.0f - 2.0f * (q->y * q->y + q->z * q->z);
    out->y = 2.0f * (q->x * q->y + q->z * q->w);
    out->z = 2.0f * (q->x * q->z - q->y * q->w);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

void Countess_ModifyJointsCallback__FP4Moby(Moby *moby)
{
    CountessState *state = moby->state;
    APEGDE_BoneComponent *bone;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 0x1B || MOBY_GetMobyAnim__FPC4Moby(moby) == 0x18) {
        return;
    }
    AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(&state->translator, moby);
    if (state->pendingAnim >= 0) {
        if (MOBY_GetMobyAnim__FPC4Moby(moby) != state->pendingAnim) {
            return;
        }
        state->pendingAnim = -1;
    }

    bone = ANIM_GetBoneComponents__FPC4MobyUi(moby, 0);
    if (MOBY_GetMobyAnim__FPC4Moby(moby) != state->jointsAnim) {
        Negate(&state->direction, &G_AtVector);
        CopyMatrix(&state->matrix, &moby->matrix);
        state->jointsAnim = MOBY_GetMobyAnim__FPC4Moby(moby);
    }
    if (bone != 0) {
        VEC3 axis;
        QUAT rotation = GetRot__20APEGDE_BoneComponent(bone);
        VEC3 pos;
        MATRIX3 turn;
        float angle;

        GetXAxis(&axis, &rotation);
        angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&state->direction, &axis, 0);
        if (GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(&axis, &state->direction)) {
            angle = -angle;
        }
        Copy(&pos, (VEC3 *)&moby->matrix.row[3]);
        VEC_ConstructRotYMat3__FP7MATRIX3f(&turn, angle);
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&moby->matrix, &state->matrix,
            &turn);
        Copy((VEC3 *)&moby->matrix.row[3], &pos);
        SetRotation(&bone->rotation, -0.5f, 0.5f, 0.5f, 0.5f);
        SetRot__20APEGDE_BoneComponentR4QUAT(bone, &bone->rotation);
    }
}
