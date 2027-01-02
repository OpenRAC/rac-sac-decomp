/* UpdateStrafeTowardsTarget__19ExpatState_EngagingP4Moby -- 400 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the enemy to its target while it strafes to the navigation point, and
 * leaves the strafe when it has made no headway for two seconds.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct ExpatState_Engaging ExpatState_Engaging;

typedef struct SpringParams {
    float field_00, field_04, field_08;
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

typedef struct ExpatData {
    char pad_00[0x68];
    VEC2 strafeDir;                 /* 0x68 */
    char pad_70[8];
    float stuckFrames;              /* 0x78 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *navigate;             /* 0x54 */
    ExpatData *data;                /* 0x58 */
} Moby;

extern const NavigateParams *ExpatShared_GetNavParamsStrafe__Fv(void);
extern float GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(Moby *moby, float *speed, float *angle,
                                                                    unsigned int flags, const SpringParams *spring);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(Navigate *navigate, VEC4 *pos, VEC2 *dir,
                                                                                const NavigateParams *params,
                                                                                unsigned int flags);
extern void ChangeSubstate__19ExpatState_EngagingUi(ExpatState_Engaging *self, unsigned int substate);
extern void Expat_Moved__FP4Moby(Moby *moby);
extern void ExpatShared_UpdateStrafeAnimations__FP4MobyP4VEC2(Moby *moby, VEC2 *dir);

void UpdateStrafeTowardsTarget__19ExpatState_EngagingP4Moby(ExpatState_Engaging *self, Moby *moby)
{
    Navigate *navigate = moby->navigate;
    ExpatData *data = moby->data;
    VEC4 *pos = &moby->pos;
    float z = pos->z;
    float x = pos->x;
    VEC2 last;

    last.x = x;
    last.y = z;
    GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(moby, &navigate->turnSpeed, &navigate->turnAngle, 0,
                                                            &ExpatShared_GetNavParamsStrafe__Fv()->turnSpring);
    if (Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(navigate, pos, &data->strafeDir,
                                                                             ExpatShared_GetNavParamsStrafe__Fv(), 0) == 2) {
        float dx = last.x - pos->x;
        float dz = last.y - pos->z;

        if (dx * dx + dz * dz <= 0.09f) {
            if (data->stuckFrames == 0.0f)
                data->stuckFrames = 50.0f;
            else if (data->stuckFrames == 1.0f)
                ChangeSubstate__19ExpatState_EngagingUi(self, 2);
        }
    }
    if (data->stuckFrames > 0.0f)
        data->stuckFrames -= 1.0f;
    Expat_Moved__FP4Moby(moby);
    ExpatShared_UpdateStrafeAnimations__FP4MobyP4VEC2(moby, &data->strafeDir);
}
