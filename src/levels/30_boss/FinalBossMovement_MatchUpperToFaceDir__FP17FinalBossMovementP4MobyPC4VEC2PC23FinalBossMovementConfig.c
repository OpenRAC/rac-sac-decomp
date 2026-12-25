/* FinalBossMovement_MatchUpperToFaceDir__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swings the upper body towards a ground direction, or towards the way the boss
 * faces when that direction is too short, and gives its manipulator the turn
 * measured from the facing direction.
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

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

extern const VEC3 G_AtVector;

extern float sqrtf(float x);
extern float acosf(float x);
extern void MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(VEC2 *dir, float *speed, const VEC2 *target, float frequency, float damping);
extern int GU_IsPointToLeft__H2Z4VEC2Z4VEC4_PCX01PCX11_b(const VEC2 *a, const VEC4 *b);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *out, float angle, const VEC3 *axis);

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

static __inline__ void SetFlat(VEC2 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ float DotFlat(const VEC2 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->z;
}

/* Normalizes a ground direction, or takes the fallback when it is too short. */
static __inline__ void NormalizeOr(VEC2 *out, const VEC2 *in, const VEC4 *fallback)
{
    float len2 = in->x * in->x + in->y * in->y;

    if (len2 < 9.5367431640625e-07f) {
        SetFlat(out, fallback);
    } else {
        float len = sqrtf(len2);
        float inv = 1.0f / len;

        out->x = inv * in->x;
        out->y = inv * in->y;
    }
}

void FinalBossMovement_MatchUpperToFaceDir__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig(FinalBossMovement *self, Moby *moby, const VEC2 *faceDir, const FinalBossMovementConfig *config)
{
    VEC2 dir;
    float angle;

    NormalizeOr(&dir, faceDir, &moby->matrix.forward);
    MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(&self->upperDir, &self->upperSpeed, &dir, config->upperFrequency, config->upperDamping);
    {
        float dot = DotFlat(&self->upperDir, &moby->matrix.forward);
        float lo = -1.0f;
        float hi = 1.0f;

        angle = acosf(*Clamp(&dot, &lo, &hi));
        if (GU_IsPointToLeft__H2Z4VEC2Z4VEC4_PCX01PCX11_b(&self->upperDir, &moby->matrix.forward)) {
            angle = -angle;
        }
    }
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&self->upperManipulator.rotation, angle, &G_AtVector);
}
