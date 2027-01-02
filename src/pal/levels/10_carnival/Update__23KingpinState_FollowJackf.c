/* Update__23KingpinState_FollowJackf -- 516 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Walks the Kingpin along his path, turning towards the point ahead; after enough
 * marked points he stops and waits before going on.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct SpringParams SpringParams;

typedef struct CurvePoint {
    VEC3 pos;                   /* 0x00 */
    int stop;                   /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int count;                  /* 0x00 */
    CurvePoint *points;         /* 0x04 */
} Curve;

typedef struct KingpinParams {
    char pad_00[0x14];
    Curve *path;                /* 0x14 */
} KingpinParams;

typedef struct Mover {
    char pad_00[0xC];
    unsigned short flags;       /* 0x0C */
} Mover;

typedef struct KingpinVars {
    char pad_00[8];
    Mover mover;                /* 0x08 */
    char pad_16[2];
    char pad_18[8];
    int anim;                   /* 0x20 */
    char pad_24[4];
    VEC3 lookAt;                /* 0x28 */
    char pad_34[0x40];
    float turnSpeed;            /* 0x74 */
    char pad_78[0x1C];
    float turnAngle;            /* 0x94 */
    char pad_98[5];
    unsigned char pathPoint;    /* 0x9D */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    KingpinParams *params;      /* 0x54 */
    KingpinVars *state;         /* 0x58 */
} Moby;

typedef struct FollowData {
    unsigned char stopsBeforeWait; /* 0x00 */
    unsigned char stopCount;    /* 0x01 */
    char pad_02[2];
    unsigned int substate;      /* 0x04 */
} FollowData;

typedef struct StateContext {
    char pad_00[0xC];
    FollowData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct KingpinState_FollowJack {
    void *vtable;               /* 0x00 */
    StateContext *context;      /* 0x04 */
} KingpinState_FollowJack;

enum { FOLLOW_WALK, FOLLOW_WAIT };

extern SpringParams D_L10_002AEA88;

extern int Kingpin_CheckFail__FP4Moby(Moby *moby);
extern void Kingpin_Moved__FP4Moby(Moby *moby);
extern void ChangeSubstate__23KingpinState_FollowJackUi(KingpinState_FollowJack *self, unsigned int substate);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *lookAt, const Curve *curve, unsigned char *point, float speed, float reach, int loop, VEC3 *a, float *b, int c);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void Update__23KingpinState_FollowJackf(KingpinState_FollowJack *self, float dt)
{
    Moby *moby = self->context->moby;
    FollowData *data = self->context->data;
    KingpinParams *params = moby->params;
    KingpinVars *vars = moby->state;

    if (Kingpin_CheckFail__FP4Moby(moby)) {
        return;
    }

    switch (data->substate) {
    case FOLLOW_WALK: {
        unsigned char lastPoint = vars->pathPoint;
        Mover *mover;

        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&moby->pos, &vars->lookAt, params->path, &vars->pathPoint,
                                                                 5.5f * (1.0f / 25.0f), 1.02f, 1, 0, 0, 1)) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 0, 0, 0);
            return;
        }
        if (lastPoint != vars->pathPoint && params->path->points[vars->pathPoint].stop) {
            if (++data->stopCount > data->stopsBeforeWait) {
                ChangeSubstate__23KingpinState_FollowJackUi(self, FOLLOW_WAIT);
            }
        }
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &vars->turnSpeed, &vars->turnAngle, &vars->lookAt,
                                                                    &D_L10_002AEA88);
        mover = &vars->mover;
        mover->flags |= 8;
        GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 1.5f, 0, 1);
        mover->flags &= ~8;
        Kingpin_Moved__FP4Moby(moby);
        break;
    }
    case FOLLOW_WAIT:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            vars->anim = 9;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.1f, 0, 1, 0.0f);
        }
        if (data->stopsBeforeWait >= data->stopCount) {
            ChangeSubstate__23KingpinState_FollowJackUi(self, FOLLOW_WALK);
        }
        break;
    }
}
