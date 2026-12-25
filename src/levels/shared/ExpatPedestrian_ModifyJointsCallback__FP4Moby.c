/* ExpatPedestrian_ModifyJointsCallback__FP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims the shoulder of a living pedestrian in its phases 1 and 2, moving it
 * towards the target like a damped spring. The matrix of the pedestrian is doubled
 * in size while the aim is worked out.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct PedestrianState {
    char pad_00[0x10];
    VEC3 target;                    /* 0x10 */
    char pad_1C[0x1C];
    QUAT shoulder;                  /* 0x38 */
    char pad_48[0x10];
    QUAT shoulderTarget;            /* 0x58 */
    float shoulderSpeed;            /* 0x68 */
} PedestrianState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[6];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    PedestrianState *state;         /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct FireShoulderInfo {
    char pad_00[0x4C];
    float strength;                 /* 0x4C */
    float damping;                  /* 0x50 */
} FireShoulderInfo;

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void ExpatShared_SetTargetAim__FP4MobyP4QUATP4VEC3(Moby *moby, QUAT *aim, VEC3 *target);
extern const FireShoulderInfo *ExpatShared_GetFireShoulderInfo__Fv(void);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed,
    const QUAT *target, float strength, float damping);

/* The matrix is doubled in size only while the aim is worked out. */
static __inline__ void AimShoulder(Moby *self, PedestrianState *state)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 2.0f, 2.0f, 2.0f);
    ExpatShared_SetTargetAim__FP4MobyP4QUATP4VEC3(self, &state->shoulderTarget, &state->target);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 0.5f, 0.5f, 0.5f);
}

static __inline__ void MoveShoulder(QUAT *shoulder, float *speed, const QUAT *target)
{
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(shoulder, speed, target,
        ExpatShared_GetFireShoulderInfo__Fv()->strength, ExpatShared_GetFireShoulderInfo__Fv()->damping);
}

void ExpatPedestrian_ModifyJointsCallback__FP4Moby(Moby *self)
{
    PedestrianState *state = self->state;

    if (self->flags & 8)
        return;
    if (self->phase == 1 || self->phase == 2) {
        AimShoulder(self, state);
        MoveShoulder(&state->shoulder, &state->shoulderSpeed, &state->shoulderTarget);
    }
}
