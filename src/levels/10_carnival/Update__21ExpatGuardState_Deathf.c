/* Update__21ExpatGuardState_Deathf -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the launched guard, stops it when it lands, and blows it up at the end of its
 * animation.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Launch {
    VEC3 velocity;                  /* 0x00 */
} Launch;

typedef struct GuardData {
    char pad_00[0x64];
    Launch launch;                  /* 0x64 */
} GuardData;

typedef struct Moby {
    char pad_00[0x58];
    GuardData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_Death {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_Death;

extern int Launch_Update__FP6LaunchP7MATRIX4f(Launch *launch, Moby *moby, float height);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void ExpatShared_BlowUp__FP4Mobyb(Moby *moby, int variant);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void SetZero(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void Update__21ExpatGuardState_Deathf(ExpatGuardState_Death *self, float dt)
{
    Moby *moby = self->machine->moby;
    GuardData *data = moby->data;

    if (Launch_Update__FP6LaunchP7MATRIX4f(&data->launch, moby, 0.6f))
        SetZero(&data->launch.velocity);
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        ExpatShared_BlowUp__FP4Mobyb(moby, 1);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
