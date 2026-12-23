/* Update__27HenchbotCarnival_GoToTargetf -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the point to walk to from the current target mode, runs the shared
 * walking state and breaks whatever stands close to the enemy.
 */

typedef struct VEC4 {
    float x;                            /* 0x00 */
    float y;                            /* 0x04 */
    float z;                            /* 0x08 */
    float w;                            /* 0x0C */
} VEC4;


typedef struct CarnivalData {
    char pad_00[0x48];
    float homeX;                        /* 0x48 */
    float homeZ;                        /* 0x4C */
    int targetMode;                     /* 0x50 */
} CarnivalData;

typedef struct Moby {
    char pad_00[0x58];
    CarnivalData *state;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct GoToTarget {
    int unk_00;                         /* 0x00 */
    StateMachine *machine;              /* 0x04 */
} GoToTarget;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, void *pos);
extern void HenchbotCarnival_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point);
extern void Update__18HenchbotGoToTargetf(GoToTarget *self, float dt);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);

static __inline__ void SetVec4(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

void Update__27HenchbotCarnival_GoToTargetf(GoToTarget *self, float dt)
{
    Moby *moby = self->machine->moby;
    CarnivalData *data = moby->state;
    VEC4 target;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    target.w = 1.0f;
    switch (data->targetMode) {
    case 3:
        HenchbotCarnival_SetNavPoint__FP4MobyP4VEC4(moby, &target);
        break;
    case 2: {
        VEC4 home;

        SetVec4(&home, data->homeX, 0.0f, data->homeZ, 1.0f);
        HenchbotCarnival_SetNavPoint__FP4MobyP4VEC4(moby, &home);
        break;
    }
    }
    Update__18HenchbotGoToTargetf(self, dt);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.4f, 0.4f, 0);
}
