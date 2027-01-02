/* FinalBossMovement_UpdateLower__FP17FinalBossMovementP4MobyPC4VEC2 -- 132 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Swings the facing direction of the boss, and with it the lower body, towards a
 * ground direction and rebuilds the other two axes of the matrix.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct QUAT {
    float x;
    float y;
    float z;
    float w;
} QUAT;

typedef struct ANIM_Manipulator {
    char pad_00[0x14];
    QUAT rotation; /* 0x14 */
    char pad_24[0x10];
} ANIM_Manipulator;

typedef struct FinalBossMovement {
    VEC2 upperDir; /* 0x00 */
    float upperSpeed; /* 0x08 */
    ANIM_Manipulator upperManipulator; /* 0x0C */
    VEC2 lowerDir; /* 0x40 */
    float lowerSpeed; /* 0x48 */
} FinalBossMovement;

typedef struct Moby {
    VEC3 right; /* 0x00 */
    float rightW; /* 0x0C */
    VEC3 up; /* 0x10 */
    float upW; /* 0x1C */
    VEC3 forward; /* 0x20 */
} Moby;

extern void MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(VEC2 *dir, float *speed, const VEC2 *target, float frequency, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *right, VEC3 *up, const VEC3 *forward);

static __inline__ void SetFlat(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ void SetGround(VEC3 *out, const VEC2 *in)
{
    out->x = in->x;
    out->z = in->y;
}

void FinalBossMovement_UpdateLower__FP17FinalBossMovementP4MobyPC4VEC2(FinalBossMovement *self, Moby *moby, const VEC2 *target)
{
    VEC2 dir;

    SetFlat(&dir, &moby->forward);
    MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(&dir, &self->lowerSpeed, target, 7.0f * (1.0f / 25.0f), 0.791889548f);
    SetGround(&moby->forward, &dir);
    moby->forward.y = 0.0f;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&moby->right, &moby->up, &moby->forward);
}
