/* Update__18JackState_WalkPathf -- 872 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one frame of Jack's walk along his path: waits until the guards are gone,
 * plays the movie behind a fade, then follows the curve and stops at marked
 * points until the player catches up.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SpringParams {
    float words[4];
} SpringParams;

typedef struct CurvePoint {
    float x;                /* 0x00 */
    float y;                /* 0x04 */
    float z;                /* 0x08 */
    int stop;               /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int count;              /* 0x00 */
    CurvePoint *points;     /* 0x04 */
} Curve;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

struct State;

typedef struct GridLink {
    char pad_00[0xC];
    unsigned short flags;   /* 0x0C */
    char pad_0E[0xA];
} GridLink;

typedef struct JackParams {
    Curve *curve;           /* 0x00 */
    void *startTrigger;     /* 0x04 */
    struct Moby *kingpin;   /* 0x08 */
    void *playerStart;      /* 0x0C */
    char pad_10[0x10];
    void *stopTriggers[1];  /* 0x20 */
} JackParams;

typedef struct JackVars {
    char pad_00[8];
    GridLink link;          /* 0x08 */
    char pad_20[4];
    StateMachine machine;   /* 0x24 */
    VEC3 lookAt;            /* 0x38 */
    float turnSpeed;        /* 0x44 */
    float turnAngle;        /* 0x48 */
    char pad_4C[4];
    unsigned char point;    /* 0x50 */
    unsigned char stop;     /* 0x51 */
    char pad_52[0x5E];
    char throwState[1];     /* 0xB0 */
} JackVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x18];
    JackParams *params;     /* 0x54 */
    JackVars *vars;         /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
} PLAYER;

typedef struct JackWalkPathSub {
    int phase;              /* 0x00 */
    char pad_04[4];
    float timer;            /* 0x08 */
} JackWalkPathSub;

typedef struct JackWalkPathMachine {
    char pad_00[0xC];
    JackWalkPathSub *sub;   /* 0x0C */
    Moby *moby;             /* 0x10 */
} JackWalkPathMachine;

typedef struct JackState_WalkPath {
    void *vtable;                   /* 0x00 */
    JackWalkPathMachine *machine;   /* 0x04 */
} JackState_WalkPath;

extern PLAYER *g_pActivePlayer;
extern unsigned char D_L10_0026E0B8[];
extern const SpringParams D_L10_002AE9D0;

extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void Kingpin_DestroyLivingGuards__FP4Moby(Moby *moby);
extern int Kingpin_CheckIfMissionComplete__FP4Moby(Moby *moby);
extern void Kingpin_JackSaysRunFool__FP4MobyUc(Moby *moby, unsigned char stop);
extern void ChangeSubstate__18JackState_WalkPathUi(JackState_WalkPath *self, unsigned int substate);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer,
    unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int loop, void (*done)(void *), void *arg,
    int flags, int fade);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC3 *position, VEC3 *ahead,
    const Curve *curve, unsigned char *point, float speed, float lead, int flat, VEC3 *direction,
    float *distance, int stopAtEnd);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int now, int children, int links);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed,
    float *angle, const VEC3 *target, const SpringParams *spring);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void Jack_Moved__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);

void Update__18JackState_WalkPathf(JackState_WalkPath *self, float dt)
{
    JackWalkPathSub *sub = self->machine->sub;
    Moby *moby = self->machine->moby;
    JackParams *params = moby->params;
    JackVars *vars = moby->vars;

    switch (sub->phase) {
    case 0:
        if (D_L10_0026E0B8[0]) {
            HUDHELP_showHelp__FPCciUibT3(0, -0x1C, 0xFFFFFFFF, 1, 0);
            Kingpin_DestroyLivingGuards__FP4Moby(params->kingpin);
            ChangeSubstate__18JackState_WalkPathUi(self, 1);
        } else if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->startTrigger, &g_pActivePlayer->pos)
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->startTrigger, &params->kingpin->pos)
            && Kingpin_CheckIfMissionComplete__FP4Moby(params->kingpin)) {
            sub->phase = 3;
        }
        break;

    case 3:
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv())
            sub->phase = 5;
        break;

    case 5:
        sub->phase = 4;
        VID_MovieRequest__FUibPFPv_vPviT1(1, 0, 0, 0, 0, 1);
        break;

    case 4:
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        sub->timer += dt;
        if (sub->timer > 0.0f) {
            ChangeSubstate__18JackState_WalkPathUi(self, 1);
            sub->phase = 6;
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, params->playerStart);
        }
        break;

    case 6:
        FADEOVERLAY_Refresh__FUiUcUcUcb(0, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            HUDHELP_showHelp__FPCciUibT3(0, -0x1C, 0xFFFFFFFF, 1, 0);
            sub->phase = 1;
            D_L10_0026E0B8[0] = 1;
        }
        /* fall through */

    case 1: {
        unsigned char lastPoint = vars->point;
        GridLink *link;

        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&moby->pos, &vars->lookAt, params->curve,
                &vars->point, 5.5f * (1.0f / 25.0f), 1.02f, 1, 0, 0, 1)) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 0, 0, 0);
            break;
        }
        if (lastPoint != vars->point && params->curve->points[vars->point].stop)
            ChangeSubstate__18JackState_WalkPathUi(self, 2);

        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &vars->turnSpeed, &vars->turnAngle,
            &vars->lookAt, &D_L10_002AE9D0);
        link = &vars->link;
        link->flags |= 8;
        GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 1.5f, 0, 1);
        link->flags &= ~8;
        Jack_Moved__FP4Moby(moby);
        break;
    }

    case 2: {
        unsigned char stop = vars->stop;

        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->stopTriggers[stop], &g_pActivePlayer->pos)) {
            Kingpin_JackSaysRunFool__FP4MobyUc(params->kingpin, stop + 1);
            SetActiveState__12StateMachineP5State(&vars->machine, (struct State *)vars->throwState);
        }
        break;
    }
    }
}
