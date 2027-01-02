/* UpdateStrafeTowardsTarget__24ExpatGuardState_EngagingP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Strafes the guard towards its target while it turns to face it, breaking
 * what stands in the way; leaves the state when the guard stays stuck.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SpringParams {
    float stiffness;                /* 0x00 */
    float damping;                  /* 0x04 */
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring;        /* 0x0C */
} NavigateParams;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
} Navigate;

typedef struct GuardData {
    char pad_00[0x58];
    VEC2 strafe;                    /* 0x58 */
    float stuckTimer;               /* 0x60 */
} GuardData;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *navigate;             /* 0x54 */
    GuardData *data;                /* 0x58 */
} Moby;

typedef struct ExpatGuardState_Engaging ExpatGuardState_Engaging;

extern NavigateParams *ExpatShared_GetNavParamsStrafe__Fv(void);
extern float GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(Moby *matrix, float *speed, float *angle, unsigned int flags, const SpringParams *spring);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(Navigate *navigate, VEC4 *pos, VEC2 *strafe, const NavigateParams *params, unsigned int flags);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern void ChangeSubstate__24ExpatGuardState_EngagingUi(ExpatGuardState_Engaging *self, unsigned int substate);
extern void ExpatGuard_Moved__FP4Moby(Moby *moby);
extern void ExpatGuard_UpdateStrafeAnimations__FP4Moby(Moby *moby);

static __inline__ void SetVec2(VEC2 *v, float x, float y)
{
    v->x = x;
    v->y = y;
}

static __inline__ float DistSq(const VEC2 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->z;

    return dx * dx + dy * dy;
}

void UpdateStrafeTowardsTarget__24ExpatGuardState_EngagingP4Moby(ExpatGuardState_Engaging *self, Moby *moby)
{
    Navigate *navigate = moby->navigate;
    GuardData *data = moby->data;
    VEC4 *pos = &moby->pos;
    VEC2 start;
    int result;

    SetVec2(&start, pos->x, pos->z);
    GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(
        moby, &navigate->turnSpeed, &navigate->turnAngle, 0, &ExpatShared_GetNavParamsStrafe__Fv()->turnSpring);
    result = Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(
        navigate, pos, &data->strafe, ExpatShared_GetNavParamsStrafe__Fv(), 0);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.1f, 0.45f, 0);
    if (result == 2 && DistSq(&start, pos) <= 0.09f) {
        if (data->stuckTimer == 0.0f) {
            data->stuckTimer = 50.0f;
        } else if (data->stuckTimer == 1.0f) {
            ChangeSubstate__24ExpatGuardState_EngagingUi(self, 8);
        }
    }
    if (data->stuckTimer > 0.0f) {
        data->stuckTimer -= 1.0f;
    }
    ExpatGuard_Moved__FP4Moby(moby);
    ExpatGuard_UpdateStrafeAnimations__FP4Moby(moby);
}
