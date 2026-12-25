/* FinalBossMovement_MatchLowerToUpper__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the lower body towards the direction the upper body faces.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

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

typedef struct Moby Moby;
typedef struct FinalBossMovementConfig FinalBossMovementConfig;

extern void FinalBossMovement_UpdateLower__FP17FinalBossMovementP4MobyPC4VEC2(FinalBossMovement *self, Moby *moby, const VEC2 *dir);

static __inline__ void Copy2(VEC2 *out, const VEC2 *in)
{
    out->x = in->x;
    out->y = in->y;
}

void FinalBossMovement_MatchLowerToUpper__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(FinalBossMovement *self, Moby *moby, const FinalBossMovementConfig *config)
{
    Copy2(&self->lowerDir, &self->upperDir);
    FinalBossMovement_UpdateLower__FP17FinalBossMovementP4MobyPC4VEC2(self, moby, &self->lowerDir);
}
