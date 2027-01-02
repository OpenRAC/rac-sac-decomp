/* Update__26ExpatGuardState_LeftBehindf -- 944 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the left-behind guard: walks to the curve, follows it, waits at the
 * marked points and finally walks back to its place by the kingpin.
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

typedef struct CurvePoint {
    float x, y, z;
    int wait;                       /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int field_00;
    CurvePoint *points;             /* 0x04 */
    char pad_08[0xC];
    unsigned short pointCount;      /* 0x14 */
} Curve;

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

typedef struct GuardData {
    char pad_00[0x20];
    unsigned int anim;              /* 0x20 */
    Moby *kingpin;                  /* 0x24 */
    char pad_28[0x14];
    Curve *curve;                   /* 0x3C */
    VEC3 curvePos;                  /* 0x40 */
    unsigned char curvePoint;       /* 0x4C */
    char pad_4D[3];
    float offsetX;                  /* 0x50 */
    float offsetZ;                  /* 0x54 */
    char pad_58[0x38];
    float searchX;                  /* 0x90 */
    float searchZ;                  /* 0x94 */
} GuardData;

typedef struct LeftBehindData {
    unsigned char reachedEnd;       /* 0x00 */
    float waitTime;                 /* 0x04 */
    unsigned int substate;          /* 0x08 */
} LeftBehindData;

typedef struct StateMachine {
    char pad_00[0xC];
    LeftBehindData *stateData;     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_LeftBehind {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_LeftBehind;

typedef struct NavigateParams NavigateParams;
typedef struct SpringParams {
    float field_00, field_04, field_08;
} SpringParams;

extern SpringParams D_L10_002AE0A0;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const VEC4 *v);
extern void ExpatGuard_BlendToWalk__FP4Moby(Moby *moby);
extern void ExpatGuard_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point);
extern const NavigateParams *ExpatShared_GetNavParamsWalk__Fv(void);
extern int ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(Moby *moby, const NavigateParams *params);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void ExpatGuard_Moved__FP4Moby(Moby *moby);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC3 *position, VEC3 *curvePos, const Curve *curve,
                                                                   unsigned char *point, float speed, float distance,
                                                                   int a6, VEC3 *a7, float *a8, int a9);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Moby *moby, float *speed, float *angle,
                                                                      const VEC3 *target, const SpringParams *spring);
extern void ChangeSubstate__26ExpatGuardState_LeftBehindUi(ExpatGuardState_LeftBehind *self, unsigned int substate);

static __inline__ void SetVec4(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void Update__26ExpatGuardState_LeftBehindf(ExpatGuardState_LeftBehind *self, float dt)
{
    Moby *moby = self->machine->moby;
    LeftBehindData *state = self->machine->stateData;
    Navigate *navigate = moby->navigate;
    GuardData *data = moby->data;

    switch (state->substate) {
    case 0:
        {
            int moving;

            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
                ExpatGuard_BlendToWalk__FP4Moby(moby);
            moving = ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(moby, ExpatShared_GetNavParamsWalk__Fv());
            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
            ExpatGuard_Moved__FP4Moby(moby);
            if (!moving) {
                if (data->curve->points[data->curvePoint].wait)
                    ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 2);
                else
                    ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 1);
            }
        }
        break;
    case 2:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            data->anim = 0x12;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x12, 0.3f, 0, 1, 0.0f);
        }
        state->waitTime -= dt;
        if (state->waitTime <= 0.0f) {
            if (state->reachedEnd)
                ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 3);
            else
                ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 1);
        }
        break;
    case 1:
        {
            unsigned char lastPoint;

            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
                ExpatGuard_BlendToWalk__FP4Moby(moby);
            lastPoint = data->curvePoint;
            if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&moby->pos, &data->curvePos, data->curve,
                                                                       &data->curvePoint, 3.0f * (1.0f / 50.0f), 1.2f,
                                                                       1, 0, 0, 1)) {
                state->reachedEnd = 1;
                if (data->curve->points[data->curve->pointCount - 1].wait)
                    ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 2);
                else
                    ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 3);
            } else if (lastPoint != data->curvePoint) {
                if (data->curve->points[data->curvePoint].wait)
                    ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 2);
            }
            GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.1f, 0.45f, 0);
            GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &navigate->turnSpeed, &navigate->turnAngle,
                                                                       &data->curvePos, &D_L10_002AE0A0);
            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
            ExpatGuard_Moved__FP4Moby(moby);
        }
        break;
    case 3:
        {
            VEC4 point;
            int moving;

            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
                ExpatGuard_BlendToWalk__FP4Moby(moby);
            SetVec4(&point, data->offsetX, 0.0f, data->offsetZ, 1.0f);
            VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&point, data->kingpin, &point);
            ExpatGuard_SetNavPoint__FP4MobyP4VEC4(moby, &point);
            moving = ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(moby, ExpatShared_GetNavParamsWalk__Fv());
            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
            ExpatGuard_Moved__FP4Moby(moby);
            if (!moving) {
                moby->mode = 0;
                data->curve = 0;
            }
        }
        break;
    }
}
