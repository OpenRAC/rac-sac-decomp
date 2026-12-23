/* BoltThief_ModifyJointsCallback__FP4Moby -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spins the propeller joint of the bolt thief at the speed of its flight mode
 * and keeps the joint in place, except during one animation.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    float matrix[3][4];         /* 0x00 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x40 - 0x3C];
    struct MobyType *type;      /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x54 - 0x45];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    unsigned int field_5C;      /* 0x5C */
    char pad_60[0x64 - 0x60];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x80 - 0x68];
} Moby;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct BoneComponent {
    char pad_00[0x14];
    VEC3 pos;                   /* 0x14 */
    QUAT rot;                   /* 0x20 */
} BoneComponent;

typedef struct BoltThiefState {
    char pad_00[0xBC];
    float spinAngle;            /* 0xBC */
    char pad_C0[0xC4 - 0xC0];
    int spinMode;               /* 0xC4 */
} BoltThiefState;

extern const VEC3 G_AtVector;
extern VEC3 g_zeroVec3;
extern float fmodf(float x, float y);
extern BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float angle, const VEC3 *axis);
extern void SetRot__20APEGDE_BoneComponentR4QUAT(BoneComponent *self, QUAT *rot);
extern void SetPos__20APEGDE_BoneComponentR4VEC3(BoneComponent *self, VEC3 *pos);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.28318548f);
    if (angle < 0.0f) {
        angle += 6.28318548f;
    }
    return angle;
}

void BoltThief_ModifyJointsCallback__FP4Moby(Moby *self)
{
    BoltThiefState *state = self->state;
    BoneComponent *bone;

    if (state->spinMode == 2) {
        state->spinAngle += 0.6f;
    } else if (state->spinMode == 1) {
        state->spinAngle += 0.2f;
    }
    state->spinAngle = WrapAngle(state->spinAngle);
    bone = ANIM_GetBoneComponents__FPC4MobyUi(self, 0x16);
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&bone->rot, state->spinAngle, &G_AtVector);
    SetRot__20APEGDE_BoneComponentR4QUAT(bone, &bone->rot);
    if (MOBY_GetMobyAnim__FPC4Moby(self) != 0x19) {
        BoneComponent *root = ANIM_GetBoneComponents__FPC4MobyUi(self, 0);

        CopyVec3(&root->pos, &g_zeroVec3);
        SetPos__20APEGDE_BoneComponentR4VEC3(bone, &root->pos);
    }
}
