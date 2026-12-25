/* FinalBossMovement_Update__FP17FinalBossMovementP4MobyP8NavigateUiPC23FinalBossMovementConfig -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steers the boss, turns the lower body along the path (reversed while the
 * backward animation plays) and the upper body towards the player, then returns
 * the walk animation that suits the angle between both halves. The result of the
 * steering call is not used.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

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

typedef struct FinalBossMovementConfig {
    unsigned int upperBone; /* 0x00 */
    unsigned int forwardAnim; /* 0x04 */
    unsigned int backwardAnim; /* 0x08 */
    float upperFrequency; /* 0x0C */
    float upperDamping; /* 0x10 */
} FinalBossMovementConfig;

typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;

extern const NavigateParams D_L30_0029A180;

extern float cosf(float x);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(Navigate *navigate, VEC4 *pos, VEC2 *dir, const NavigateParams *params, unsigned int flags);
extern void FinalBossMovement_UpdateLower__FP17FinalBossMovementP4MobyPC4VEC2(FinalBossMovement *self, Moby *moby, const VEC2 *target);
extern void FinalBossMovement_MatchUpperToPlayer__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(FinalBossMovement *self, Moby *moby, const FinalBossMovementConfig *config);

static __inline__ void Copy2(VEC2 *out, const VEC2 *in)
{
    out->x = in->x;
    out->y = in->y;
}

static __inline__ void Negate2(VEC2 *out, const VEC2 *in)
{
    out->x = -in->x;
    out->y = -in->y;
}

static __inline__ float Dot2(const VEC2 *a, const VEC2 *b)
{
    return a->x * b->x + a->y * b->y;
}

unsigned int FinalBossMovement_Update__FP17FinalBossMovementP4MobyP8NavigateUiPC23FinalBossMovementConfig(FinalBossMovement *self, Moby *moby, Navigate *navigate, unsigned int anim, const FinalBossMovementConfig *config)
{
    VEC2 dir;
    float alignment;

    Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(navigate, &moby->matrix.pos, &self->lowerDir, &D_L30_0029A180, 0);
    if (anim == config->backwardAnim) {
        Negate2(&dir, &self->lowerDir);
    } else {
        Copy2(&dir, &self->lowerDir);
    }
    FinalBossMovement_UpdateLower__FP17FinalBossMovementP4MobyPC4VEC2(self, moby, &dir);
    FinalBossMovement_MatchUpperToPlayer__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(self, moby, config);
    alignment = Dot2(&self->upperDir, &self->lowerDir);
    if (anim == config->backwardAnim) {
        if (alignment >= cosf(1.91986215f)) {
            return config->forwardAnim;
        }
        return config->backwardAnim;
    }
    if (!(alignment <= cosf(2.09439516f))) {
        return config->forwardAnim;
    }
    return config->backwardAnim;
}
