/* Update__24ExpatGuardState_Engagingf -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the substate of a guard in a fight: strafe towards the target, strafe
 * between shots, look for a firing position, aim, fire up to three times and
 * recover.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

struct Navigate;
struct GuardVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    struct Navigate *navigate;  /* 0x54 */
    struct GuardVars *vars;     /* 0x58 */
} Moby;

typedef struct GuardVars {
    char pad_00[0x58];
    VEC2 strafeDir;             /* 0x58 */
    char pad_60[0x3C];
    int fired;                  /* 0x9C */
} GuardVars;

typedef struct EngagingData {
    VEC3 aim;                   /* 0x00 */
    float stepX;                /* 0x0C */
    float stepZ;                /* 0x10 */
} EngagingData;

typedef struct StateOwner {
    char pad_00[0xC];
    EngagingData *data;   /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateOwner;

typedef struct EngagingState {
    int unk_00;
    StateOwner *owner;          /* 0x04 */
    int unk_08;
    unsigned int shots;         /* 0x0C */
    unsigned char strafeTimer;  /* 0x10 */
    unsigned char fireTimer;    /* 0x11 */
    char pad_12[0x12];
    unsigned int substate;      /* 0x24 */
} EngagingState;

struct NavigateParams;

extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void UpdateFireSubstate__24ExpatGuardState_EngagingP4Moby(EngagingState *self, Moby *moby);
extern void UpdateStrafeTowardsTarget__24ExpatGuardState_EngagingP4Moby(EngagingState *self, Moby *moby);
extern void UpdateStrafeBetweenShots__24ExpatGuardState_EngagingP4Moby(EngagingState *self, Moby *moby);
extern void ChangeSubstate__24ExpatGuardState_EngagingUi(EngagingState *self, unsigned int substate);
extern void SetNavPoint__24ExpatGuardState_EngagingP4MobyP8NavigatePC4VEC4(EngagingState *self, Moby *moby, struct Navigate *navigate, const VEC4 *point);
extern const struct NavigateParams *ExpatShared_GetNavParamsStrafe__Fv(void);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(struct Navigate *navigate, VEC3 *pos, VEC2 *dir, const struct NavigateParams *params, unsigned int flags);
extern void ExpatGuard_UpdateStrafeAnimations__FP4Moby(Moby *moby);

void Update__24ExpatGuardState_Engagingf(EngagingState *self, float dt)
{
    Moby *moby = self->owner->moby;
    struct Navigate *navigate = moby->navigate;
    GuardVars *vars = moby->vars;

    if (self->fireTimer != 0)
        self->fireTimer--;
    UpdateFireSubstate__24ExpatGuardState_EngagingP4Moby(self, moby);

    switch (self->substate) {
    case 6:
        if (self->strafeTimer != 0)
            self->strafeTimer--;
        UpdateStrafeTowardsTarget__24ExpatGuardState_EngagingP4Moby(self, moby);
        break;
    case 7:
        UpdateStrafeBetweenShots__24ExpatGuardState_EngagingP4Moby(self, moby);
        break;
    case 8:
        if (self->fireTimer == 0 && GU_IsOnScreen__FPC4VEC3(&moby->pos)) {
            ChangeSubstate__24ExpatGuardState_EngagingUi(self, 9);
        } else {
            const VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);
            VEC4 point;

            point.x = target->x;
            point.y = target->y;
            point.z = target->z;
            point.w = 1.0f;
            SetNavPoint__24ExpatGuardState_EngagingP4MobyP8NavigatePC4VEC4(self, moby, navigate, &point);
            Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(navigate, &moby->pos, &vars->strafeDir, ExpatShared_GetNavParamsStrafe__Fv(), 0);
            ExpatGuard_UpdateStrafeAnimations__FP4Moby(moby);
        }
        break;
    case 9:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            ChangeSubstate__24ExpatGuardState_EngagingUi(self, 10);
        break;
    case 10:
        if (!vars->fired && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.06666667f) {
            vars->fired = 1;
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (++self->shots < 3) {
                EngagingData *data = self->owner->data;

                data->aim.x += data->stepX;
                data->aim.z += data->stepZ;
                ChangeSubstate__24ExpatGuardState_EngagingUi(self, 10);
            } else {
                ChangeSubstate__24ExpatGuardState_EngagingUi(self, 11);
            }
        }
        break;
    case 11:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            self->fireTimer = 0;
            self->strafeTimer = 0;
            ChangeSubstate__24ExpatGuardState_EngagingUi(self, 7);
        }
        break;
    }
}
