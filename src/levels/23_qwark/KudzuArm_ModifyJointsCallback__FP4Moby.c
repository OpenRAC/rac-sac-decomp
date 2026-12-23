/* KudzuArm_ModifyJointsCallback__FP4Moby -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps one joint of the arm turning about the forward axis of the arm while the arm is in
 * the last phase of its third mode.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) VEC4;
typedef struct { VEC4 row[3]; } MATRIX3;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) QUAT;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x20];
    QUAT rot;                               /* 0x20 */
} APEGDE_BoneComponent;

typedef struct KudzuArmState {
    char pad_00[0x18];
    float direction;                        /* 0x18 */
} KudzuArmState;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;                           /* 0x10 */
    char pad_1C[0x28];
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    KudzuArmState *state;                   /* 0x58 */
    char pad_5C[0x14];
    float angle;                            /* 0x70 */
} Moby;

extern float floorf(float x);
extern APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *out, const MATRIX3 *m);
extern void Quat_Multiply__FP4QUATPC4QUATT1(QUAT *out, const QUAT *a, const QUAT *b);
extern void SetRot__20APEGDE_BoneComponentR4QUAT(APEGDE_BoneComponent *self, QUAT *rot);

/* Brings an angle into the range from -pi to pi. */
static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

static __inline__ void Scale(VEC4 *out, const VEC3 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

void KudzuArm_ModifyJointsCallback__FP4Moby(Moby *self)
{
    KudzuArmState *state = self->state;

    if (self->mode == 3 && self->phase == 3) {
        APEGDE_BoneComponent *bone = ANIM_GetBoneComponents__FPC4MobyUi(self, 2);
        MATRIX3 matrix;
        VEC4 axis;
        QUAT rot;

        self->angle -= 0.01f;
        self->angle = WrapAngle(self->angle);
        Scale(&axis, &self->forward, state->direction);
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&matrix, (VEC3 *)&axis, self->angle);
        SetIdentity(&rot);
        Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&rot, &matrix);
        Quat_Multiply__FP4QUATPC4QUATT1(&bone->rot, &bone->rot, &rot);
        SetRot__20APEGDE_BoneComponentR4QUAT(bone, &bone->rot);
    }
}
