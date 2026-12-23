/* GCP_AnimModifyJointsCallback__FP4Moby -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the root bone of Giant Clank, damps one joint of the rocket form, and
 * turns the torso towards the target of the blaster he holds.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct QUAT {
    float x, y, z, w;               /* 0x00 */
} QUAT;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x14];
    VEC3 pos;                       /* 0x14 */
    QUAT rot;                       /* 0x20 */
} APEGDE_BoneComponent;

struct GiantClankPlayer;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    struct GiantClankPlayer **state; /* 0x58 */
} Moby;

typedef struct AngleEase {
    float angle;                    /* 0x00 */
    float unk_04;                   /* 0x04 */
    float velocity;                 /* 0x08 */
    float acceleration;             /* 0x0C */
    float damping;                  /* 0x10 */
    float limit;                    /* 0x14 */
} AngleEase;

typedef struct GiantClankJoints {
    char pad_000[0xB4];
    QUAT torsoRot;                  /* 0x0B4 */
    char pad_0C4[0x44];
    AngleEase torso;                /* 0x108 */
} GiantClankJoints;

typedef struct GiantClankPlayer {
    char pad_000[0x3B4];
    Moby *held;                     /* 0x3B4 */
    char pad_3B8[4];
    GiantClankJoints joints;        /* 0x3BC */
    char pad_4DC[0x60C];
    float scale;                    /* 0xAE8 */
    char pad_AEC[0x144];
    VEC3 bonePos;                   /* 0xC30 */
} GiantClankPlayer;

typedef struct McpGlobals {
    char pad_000[0x2F8];
    signed char form;               /* 0x2F8 */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *instance;           /* 0x00 */
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern const VEC3 D_L05_00238620;
extern float sqrtf(float x);
extern APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern void SetPos__20APEGDE_BoneComponentR4VEC3(APEGDE_BoneComponent *self, VEC3 *pos);
extern void SetRot__20APEGDE_BoneComponentR4QUAT(APEGDE_BoneComponent *self, QUAT *rot);
extern void Quat_ConvertToAngleAxis__FPfP4VEC3PC4QUAT(float *angle, VEC3 *axis, const QUAT *q);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float angle, const VEC3 *axis);
extern int GiantQwarkBlaster_GetTargetPos__FP4MobyP4VEC3(Moby *blaster, VEC3 *pos);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int isSigned);
extern void GU_AccelDescel_Ang__FPffT0fff(float *position, float target, float *velocity,
                                          float acceleration, float damping, float limit);

static __inline__ void VEC_DivideXZ(VEC3 *v, float divisor)
{
    float inv = 1.0f / divisor;

    v->x = inv * v->x;
    v->z = inv * v->z;
}

/* Level direction from one point to another, or the fallback when they are too close. */
static __inline__ void DirectionXZ(VEC3 *out, const VEC3 *from, const VEC3 *to, const VEC3 *fallback)
{
    float square;

    out->x = to->x - from->x;
    out->y = 0.0f;
    out->z = to->z - from->z;
    square = out->x * out->x + out->z * out->z;
    if (square < 0.00000095367432f) {
        out->x = fallback->x;
        out->z = fallback->z;
    } else {
        VEC_DivideXZ(out, sqrtf(square));
    }
}

static __inline__ void VEC_Divide(VEC3 *out, const VEC3 *in, float divisor)
{
    float inv = 1.0f / divisor;

    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

/* Keeps only a tenth of a bone's rotation. */
static __inline__ void DampRotation(APEGDE_BoneComponent *bone)
{
    VEC3 axis;
    float angle;

    Quat_ConvertToAngleAxis__FPfP4VEC3PC4QUAT(&angle, &axis, &bone->rot);
    angle *= 0.1f;
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&bone->rot, angle, &axis);
    SetRot__20APEGDE_BoneComponentR4QUAT(bone, &bone->rot);
}

static __inline__ void TurnTorso(GiantClankJoints *joints, float target)
{
    GU_AccelDescel_Ang__FPffT0fff(&joints->torso.angle, target, &joints->torso.velocity,
                                  joints->torso.acceleration, joints->torso.damping,
                                  joints->torso.limit);
}

/* The moby a link points to, or null. */
static __inline__ Moby *GetLinked(Moby *const *link)
{
    return *link;
}

void GCP_AnimModifyJointsCallback__FP4Moby(Moby *moby)
{
    GiantClankPlayer *player = *moby->state;
    GiantClankJoints *joints;
    float turn;
    const VEC3 *forward;
    APEGDE_BoneComponent *bone = ANIM_GetBoneComponents__FPC4MobyUi(moby, 0);

    if (bone != 0) {
        bone->pos.y += 1.0f;
        SetPos__20APEGDE_BoneComponentR4VEC3(bone, &bone->pos);
    }
    if (g_pMcpGlobals.instance->form == 0x17) {
        bone = ANIM_GetBoneComponents__FPC4MobyUi(moby, 0x1A);
        DampRotation(bone);
    }

    joints = &player->joints;
    forward = (const VEC3 *)&moby->matrix.row[2];
    turn = 0.0f;
    if (GetLinked(&player->held) != 0) {
        VEC3 target;

        if (GiantQwarkBlaster_GetTargetPos__FP4MobyP4VEC3(GetLinked(&player->held), &target)) {
            VEC3 pos;
            VEC3 direction;
            VEC3 facing;
            float low, high;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &moby->matrix, &player->bonePos);
            DirectionXZ(&direction, &pos, &target, forward);
            VEC_Divide(&facing, forward, player->scale);
            turn = VEC_AngleBetweenVectors__FPC4VEC3T0b(&direction, &facing, 1);
            low = -0.5235988f;
            high = 0.5235988f;
            turn = *Clamp(&turn, &low, &high);
        }
    }
    TurnTorso(joints, turn);
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&joints->torsoRot, joints->torso.angle, &D_L05_00238620);
}
