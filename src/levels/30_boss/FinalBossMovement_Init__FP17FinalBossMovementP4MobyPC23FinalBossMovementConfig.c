/* FinalBossMovement_Init__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches the manipulator that turns the upper body and starts both the upper
 * and the lower body facing the way the boss faces.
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

typedef struct ANIM_Mixer ANIM_Mixer;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x8];
    ANIM_Mixer *mixer; /* 0x48 */
} Moby;

extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator, unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer, ANIM_Manipulator *manipulator);

static __inline__ void SetFlat(VEC2 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->z;
}

void FinalBossMovement_Init__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(FinalBossMovement *self, Moby *moby, const FinalBossMovementConfig *config)
{
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&self->upperManipulator, config->upperBone, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(moby->mixer, &self->upperManipulator);
    self->upperSpeed = 0.0f;
    self->lowerSpeed = 0.0f;
    SetFlat(&self->lowerDir, &moby->matrix.forward);
    SetFlat(&self->upperDir, &moby->matrix.forward);
}
