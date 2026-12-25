/* Update__23BoltThief_CapturedClankf -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends to animation 2 when the current one has ended and turns the
 * thief towards its target.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct CapturedClankData {
    float turnSpeed;            /* 0x00 */
    float turnAngle;            /* 0x04 */
} CapturedClankData;

typedef struct StateMachine {
    char pad_00[0xC];
    CapturedClankData *data;       /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_CapturedClank {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_CapturedClank;

extern char D_L16_002B77DC[];

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart,
                                               float start);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC4 *pos);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Moby *matrix, float *speed, float *angle,
                                                                      const VEC4 *pos, const void *spring);

void Update__23BoltThief_CapturedClankf(BoltThief_CapturedClank *self, float dt)
{
    Moby *moby = self->machine->moby;
    CapturedClankData *data = self->machine->data;
    VEC4 target;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
    }
    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &data->turnSpeed, &data->turnAngle, &target,
                                                              D_L16_002B77DC);
}
