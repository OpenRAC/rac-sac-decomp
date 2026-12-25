/* Update__29ExpatGuardState_CapturedClankf -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the guard's idle animation going and turns it to the target.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct SpringParams;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
} Navigate;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate;             /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_CapturedClank {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_CapturedClank;

extern const struct SpringParams D_L10_002AE0A0;

extern void ExpatShared_UpdateIdleAnim__FP4Mobyf(Moby *moby, float blend);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Moby *moby, float *speed, float *angle, const VEC3 *target,
                                                                      const struct SpringParams *spring);

void Update__29ExpatGuardState_CapturedClankf(ExpatGuardState_CapturedClank *self, float dt)
{
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;
    VEC3 target;

    ExpatShared_UpdateIdleAnim__FP4Mobyf(moby, 0.3f);
    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &navigate->turnSpeed, &navigate->turnAngle, &target,
                                                              &D_L10_002AE0A0);
}
