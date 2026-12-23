/* Update__19ExpatState_Engagingf -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the fight of an expat: strafing, walking to a place with a view of the
 * target, and firing a series of shots.
 */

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

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct ExpatData {
    char pad_00[0x68];
    VEC2 strafe; /* 0x68 */
    char pad_70[0x4];
    int fired;   /* 0x74 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                  /* 0x30 */
    char pad_40[0x14];
    struct Navigate *navigate; /* 0x54 */
    ExpatData *state;          /* 0x58 */
} Moby;

typedef struct AimData {
    VEC3 pos;  /* 0x00 */
    VEC2 step; /* 0x0C */
} AimData;

typedef struct StateMachine {
    char pad_00[0xC];
    AimData *data; /* 0x0C */
    Moby *moby;    /* 0x10 */
} StateMachine;

typedef struct ExpatState_Engaging {
    int unk_00;
    StateMachine *machine;     /* 0x04 */
    int unk_08;
    unsigned int shots;        /* 0x0C */
    unsigned char strafeDelay; /* 0x10 */
    unsigned char fireDelay;   /* 0x11 */
    char pad_12[0x12];
    unsigned int substate;     /* 0x24 */
    float timer;               /* 0x28 */
} ExpatState_Engaging;

struct NavigateParams;

extern int GU_IsOnScreen__FPC4VEC3(const VEC4 *pos);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void UpdateFireSubstate__19ExpatState_EngagingP4Moby(ExpatState_Engaging *self, Moby *moby);
extern void UpdateStrafeTowardsTarget__19ExpatState_EngagingP4Moby(ExpatState_Engaging *self, Moby *moby);
extern void UpdateStrafeBetweenShots__19ExpatState_EngagingP4Moby(ExpatState_Engaging *self, Moby *moby);
extern void ChangeSubstate__19ExpatState_EngagingUi(ExpatState_Engaging *self, unsigned int substate);
extern void SetNavPoint__19ExpatState_EngagingP4MobyP8NavigatePC4VEC4(ExpatState_Engaging *self, Moby *moby, struct Navigate *navigate, const VEC4 *point);
extern const struct NavigateParams *ExpatShared_GetNavParamsStrafe__Fv(void);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(struct Navigate *navigate, VEC4 *pos, VEC2 *strafe, const struct NavigateParams *params, unsigned int flags);
extern void ExpatShared_UpdateStrafeAnimations__FP4MobyP4VEC2(Moby *moby, VEC2 *strafe);

void Update__19ExpatState_Engagingf(ExpatState_Engaging *self, float dt)
{
    Moby *moby = self->machine->moby;
    struct Navigate *navigate = moby->navigate;
    ExpatData *state = moby->state;

    if (self->timer != 0.0f) {
        self->timer -= dt;
    }
    if (self->fireDelay != 0) {
        self->fireDelay--;
    }
    UpdateFireSubstate__19ExpatState_EngagingP4Moby(self, moby);
    switch (self->substate) {
    case 0:
        if (self->strafeDelay != 0) {
            self->strafeDelay--;
        }
        UpdateStrafeTowardsTarget__19ExpatState_EngagingP4Moby(self, moby);
        break;
    case 1:
        UpdateStrafeBetweenShots__19ExpatState_EngagingP4Moby(self, moby);
        break;
    case 2:
        if (self->fireDelay == 0 && GU_IsOnScreen__FPC4VEC3(&moby->pos)) {
            ChangeSubstate__19ExpatState_EngagingUi(self, 3);
        } else {
            VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);
            VEC4 point;

            point.x = target->x;
            point.y = target->y;
            point.z = target->z;
            point.w = 1.0f;
            SetNavPoint__19ExpatState_EngagingP4MobyP8NavigatePC4VEC4(self, moby, navigate, &point);
            Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(navigate, &moby->pos, &state->strafe, ExpatShared_GetNavParamsStrafe__Fv(), 0);
            ExpatShared_UpdateStrafeAnimations__FP4MobyP4VEC2(moby, &state->strafe);
        }
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ChangeSubstate__19ExpatState_EngagingUi(self, 4);
        }
        break;
    case 4:
        if (state->fired == 0 && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 1.0f / 15.0f) {
            state->fired = 1;
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            self->shots++;
            if (self->shots < 3) {
                AimData *data = self->machine->data;

                data->pos.x += data->step.x;
                data->pos.z += data->step.y;
                ChangeSubstate__19ExpatState_EngagingUi(self, 4);
            } else {
                ChangeSubstate__19ExpatState_EngagingUi(self, 5);
            }
        }
        break;
    case 5:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            self->fireDelay = 0;
            self->strafeDelay = 0;
            ChangeSubstate__19ExpatState_EngagingUi(self, 1);
        }
        break;
    }
}
