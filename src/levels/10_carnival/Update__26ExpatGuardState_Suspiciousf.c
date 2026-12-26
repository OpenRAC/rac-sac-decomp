/* Update__26ExpatGuardState_Suspiciousf -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the suspicious guard to the point it investigates, then lets it idle
 * there.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
    char pad_10[0xC];
    int field_1C;                   /* 0x1C */
    int field_20;                   /* 0x20 */
    int field_24;                   /* 0x24 */
} Navigate;

struct GuardData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Navigate *navigate;             /* 0x54 */
    struct GuardData *data;         /* 0x58 */
} Moby;

typedef struct SuspiciousData {
    unsigned int substate;          /* 0x00 */
} SuspiciousData;

typedef struct StateMachine {
    char pad_00[0xC];
    SuspiciousData *stateData;     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_Suspicious {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_Suspicious;

typedef struct NavigateParams NavigateParams;

extern const NavigateParams *ExpatShared_GetNavParamsRun__Fv(void);
extern int ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(Moby *moby, const NavigateParams *params);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void ExpatGuard_Moved__FP4Moby(Moby *moby);
extern void ExpatShared_UpdateIdleAnim__FP4Mobyf(Moby *moby, float blend);
extern void ChangeSubstate__26ExpatGuardState_SuspiciousUi(ExpatGuardState_Suspicious *self, unsigned int substate);

void Update__26ExpatGuardState_Suspiciousf(ExpatGuardState_Suspicious *self, float dt)
{
    SuspiciousData *state = self->machine->stateData;
    Moby *moby = self->machine->moby;
    int moving;

    switch (state->substate) {
    case 4:
        moving = ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(moby, ExpatShared_GetNavParamsRun__Fv());
        GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
        ExpatGuard_Moved__FP4Moby(moby);
        if (!moving)
            ChangeSubstate__26ExpatGuardState_SuspiciousUi(self, 5);
        break;
    case 5:
        ExpatShared_UpdateIdleAnim__FP4Mobyf(moby, 0.3f);
        break;
    }
}
