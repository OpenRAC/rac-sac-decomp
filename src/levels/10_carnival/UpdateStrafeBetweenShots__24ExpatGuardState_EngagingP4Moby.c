/* UpdateStrafeBetweenShots__24ExpatGuardState_EngagingP4Moby -- 868 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Strafes around the target while the guard waits to fire again, breaking what stands
 * in its way: the point to walk to lies on a circle around the target, as far along it
 * as the guard can go before the next shot. The limited cosine is worked out twice, and
 * the sideways direction is cleared before it is set and copied once more than needed,
 * as in the original code.
 *
 * Adapted from rac-sac-decomp
 * src/levels/29_base/UpdateStrafeBetweenShots__19ExpatState_EngagingP4Moby.c.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct SpringParams {
    float field_00, field_04, field_08;
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring;        /* 0x0C */
    float speed;                    /* 0x18 */
} NavigateParams;

typedef struct Navigate {
    VEC2 target;                    /* 0x00 */
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
} Navigate;

typedef struct GuardData {
    char pad_00[0x58];
    VEC2 strafeDir;                 /* 0x58 */
} GuardData;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *navigate;             /* 0x54 */
    GuardData *data;                /* 0x58 */
} Moby;

typedef struct ExpatGuardState_Engaging {
    char pad_00[0x11];
    unsigned char fireDelay;        /* 0x11 */
    unsigned char strafeRight;      /* 0x12 */
} ExpatGuardState_Engaging;

#define STRAFE_RADIUS 10.0f

extern float sqrtf(float x);
extern const MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int index, const VEC3 *from, VEC2 *dir);
extern const NavigateParams *ExpatShared_GetNavParamsStrafe__Fv(void);
extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(Moby *moby, float *speed, float *angle,
                                                                     unsigned int flags, const SpringParams *spring);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(Navigate *navigate, VEC4 *pos, VEC2 *dir,
                                                                                const NavigateParams *params,
                                                                                unsigned int flags);
extern void ChangeSubstate__24ExpatGuardState_EngagingUi(ExpatGuardState_Engaging *self, unsigned int substate);
extern int ExpatGuard_MoveIntoFrustum__FP4Moby(Moby *moby);
extern void ExpatGuard_Moved__FP4Moby(Moby *moby);
extern void ExpatGuard_UpdateStrafeAnimations__FP4Moby(Moby *moby);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

/* The smaller of a value and 1; the limit is kept in a variable of its own. */
#define MIN_ONE(value, limit) (*((limit) = 1.0f, Min(&(value), &(limit))))

static __inline__ void Copy(VEC2 *out, const VEC2 *in)
{
    *out = *in;
}

static __inline__ void AddScaled(VEC2 *out, const VEC3 *a, const VEC2 *dir, float s)
{
    out->x = a->x + dir->x * s;
    out->y = a->z + dir->y * s;
}

static __inline__ int IsRightOfCamera(const VEC2 *dir)
{
    const MATRIX4 *camera = CAMDRIVER_GetWorldMatrix__Fv();

    return dir->x * camera->row[0].x + dir->y * camera->row[0].z > 0.0f;
}

static __inline__ void WalkToTarget(Navigate *navigate)
{
    VEC3 point;

    point.x = navigate->target.x;
    point.z = navigate->target.y;
    point.y = 0.0f;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &point, 1);
}

void UpdateStrafeBetweenShots__24ExpatGuardState_EngagingP4Moby(ExpatGuardState_Engaging *self, Moby *moby)
{
    Navigate *navigate = moby->navigate;
    GuardData *data = moby->data;
    VEC2 dir;
    float distance;
    float reach;
    int walking;

    if (ExpatGuard_MoveIntoFrustum__FP4Moby(moby)) {
        ChangeSubstate__24ExpatGuardState_EngagingUi(self, 6);
        return;
    }
    if (self->fireDelay == 0) {
        ChangeSubstate__24ExpatGuardState_EngagingUi(self, 9);
        return;
    }
    GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(moby, &navigate->turnSpeed, &navigate->turnAngle, 0,
                                                            &ExpatShared_GetNavParamsStrafe__Fv()->turnSpring);
    distance = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, (const VEC3 *)&moby->pos, &dir);
    reach = self->fireDelay * ExpatShared_GetNavParamsStrafe__Fv()->speed;
    if (__builtin_fabsf(distance - STRAFE_RADIUS) >= reach) {
        AddScaled(&navigate->target, ENEMYTARGET_GetTargetPos__FUi(0), &dir, -STRAFE_RADIUS);
    } else {
        VEC2 side;
        VEC2 turned;
        float cosine = (distance * distance + STRAFE_RADIUS * STRAFE_RADIUS - reach * reach) / (2.0f * distance * STRAFE_RADIUS);
        float along = cosine * STRAFE_RADIUS;
        float limitA;
        float limitB;
        float offset;
        int right;

        AddScaled(&navigate->target, ENEMYTARGET_GetTargetPos__FUi(0), &dir, -along);
        offset = sqrtf(1.0f - MIN_ONE(cosine, limitA) * MIN_ONE(cosine, limitB)) * STRAFE_RADIUS;
        turned = (VEC2) { -dir.y, dir.x };
        Copy(&side, &turned);
        right = IsRightOfCamera(&side);
        if ((right && !self->strafeRight) || (!right && self->strafeRight))
            offset = -offset;
        navigate->target.x += side.x * offset;
        navigate->target.y += side.y * offset;
    }
    WalkToTarget(navigate);
    walking = Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(navigate, &moby->pos,
        &data->strafeDir, ExpatShared_GetNavParamsStrafe__Fv(), 0);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.1f, 0.45f, 0);
    if (!walking) {
        ChangeSubstate__24ExpatGuardState_EngagingUi(self, 9);
        return;
    }
    ExpatGuard_Moved__FP4Moby(moby);
    ExpatGuard_UpdateStrafeAnimations__FP4Moby(moby);
}
