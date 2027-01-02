/* Update__21KingpinState_WalkPathf -- 1076 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Walks the kingpin along his curve and stops at the zones on the way: the first
 * trigger of a zone makes him suspicious, the second lets him wait before he goes on
 * to the next zone. Without guards he hurries, less so the farther the player is.
 * The results of the help, turning and floor calls are dropped.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Curve Curve;
typedef struct Trigger Trigger;
typedef struct KingpinParams KingpinParams;
typedef struct ZoneGroup ZoneGroup;
typedef struct ZoneParams ZoneParams;
typedef struct Moby Moby;

typedef struct SpringParams {
    float words[4];                 /* 0x00 */
} SpringParams;

/* Progress of the skill points: 1 to 63 while one can still be won, 64 won, 128 lost. */
typedef struct SkillPointTempData {
    unsigned char pad_00[0xC];
    unsigned char field_0C;         /* 0x0C */
    unsigned char pad_0D;
    unsigned char field_0E;         /* 0x0E */
} SkillPointTempData;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct WalkPathData {
    int walkSpeed;                  /* 0x00: 0 normal, 1 without guards */
} WalkPathData;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    WalkPathData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GridNode {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} GridNode;

typedef struct KingpinVars {
    char pad_00[8];
    GridNode node;                  /* 0x08 */
    char pad_16[0xA];
    int anim;                       /* 0x20 */
    int zonePhase;                  /* 0x24 */
    VEC3 curvePos;                  /* 0x28 */
    MATRIX4 walkMatrix;             /* 0x34 */
    float turnSpeed;                /* 0x74 */
    char pad_78[0x1C];
    float turnAngle;                /* 0x94 */
    char pad_98[5];
    unsigned char curveIndex;       /* 0x9D */
    unsigned char zone;             /* 0x9E */
    char pad_9F[0x49];
    StateMachine machine;           /* 0xE8 */
    char pad_FC[4];
    State idle;                     /* 0x100 */
    State walkPath;                 /* 0x10C */
    State suspicious;               /* 0x118 */
} KingpinVars;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45: member count of a group */
    char pad_46[0xE];
    union {
        KingpinParams *kingpin;
        ZoneGroup *group;
        ZoneParams *zone;
    } params;                       /* 0x54 */
    KingpinVars *vars;              /* 0x58 */
};

struct ZoneGroup {
    Moby *members[0];               /* 0x00: as many as the mode of the group says */
};

struct ZoneParams {
    Trigger *suspectTrigger;        /* 0x00 */
    Trigger *waitTrigger;           /* 0x04 */
    Curve *wanderCurve;             /* 0x08 */
};

struct KingpinParams {
    Curve *path;                    /* 0x00 */
    Moby *zones;                    /* 0x04 */
    char pad_08[0x14];
    Trigger *skillTrigger;          /* 0x1C */
};

typedef struct KingpinState_WalkPath {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} KingpinState_WalkPath;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern SkillPointTempData g_skillPointTempData;
extern const char D_L10_002AAC98[]; /* "ht_cannot_let" */
extern const char D_L10_002AACA8[]; /* "ht_rio_post_disguise" */
extern const SpringParams D_L10_002AEA88;

extern int Kingpin_GetLivingGuardCount__FP4Moby(Moby *self);
extern int Kingpin_CheckFail__FP4Moby(Moby *self);
extern void Kingpin_Moved__FP4Moby(Moby *self);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(
    VEC4 *pos, VEC3 *curvePos, const Curve *curve, unsigned char *index, float speed, float smooth,
    int a, VEC3 *b, float *c, int d);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
    MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *pos, float height, float *floor, int snap);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern void Init__17KingpinState_IdleUiUiP5State(State *self, unsigned int type, unsigned int a,
                                                 State *next);
extern void SetWanderCurve__23KingpinState_SuspiciousP5Curve(State *self, Curve *curve);

static __inline__ float Max(float a, float b)
{
    if (a < b)
        a = b;
    return a;
}

#define SHOW_HELP(text, id, a) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, a, 0); \
    } while (0)

/* Switches the kingpin to another animation and remembers which one it is. */
#define SET_ANIM(moby, vars, id) \
    do { \
        (vars)->anim = (id); \
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, id, 0.1f, 0, 1, 0.0f); \
    } while (0)

static __inline__ float DistSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

void Update__21KingpinState_WalkPathf(KingpinState_WalkPath *self, float dt)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    WalkPathData *data = machine->data;
    KingpinParams *params = moby->params.kingpin;
    KingpinVars *vars = moby->vars;
    float speed;

    if (data->walkSpeed == 0 && Kingpin_GetLivingGuardCount__FP4Moby(moby) == 0) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x15C);
        SHOW_HELP(D_L10_002AAC98, -0x15C, 0);
        data->walkSpeed = 1;
        SET_ANIM(moby, vars, 3);
    }
    speed = 1.5f * (1.0f / 25.0f);
    if (data->walkSpeed == 1) {
        float far = Max(DistSq(&g_pActivePlayer->pos, (VEC3 *)&moby->matrix.pos) - 100.0f, 0.0f);

        speed = far / 800.0f * (3.0f * (1.0f / 25.0f) - 5.5f * (1.0f / 25.0f)) + 5.5f * (1.0f / 25.0f);
        if (g_skillPointTempData.field_0E > 0 && g_skillPointTempData.field_0E < 64) {
            if (params->skillTrigger != 0
                && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->skillTrigger, (VEC3 *)&moby->matrix.pos)) {
                HUD_oneLiner__FPCcUi(0, 0x765);
                GLOBAL_SetFlagBit__FUiUcUc(26, 0xFF, 5);
                g_skillPointTempData.field_0E = 64;
            }
        }
    }
    if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(
            &moby->matrix.pos, &vars->curvePos, params->path, &vars->curveIndex, speed, 1.02f, 1, 0, 0, 1)) {
        SetActiveState__12StateMachineP5State(&vars->machine, &vars->idle);
        Init__17KingpinState_IdleUiUiP5State(&vars->idle, 1, 0, &vars->walkPath);
    }
    if (!Kingpin_CheckFail__FP4Moby(moby)) {
        GridNode *node;
        Moby *zones;
        unsigned int count;

        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
            &moby->matrix, &vars->turnSpeed, &vars->turnAngle, &vars->curvePos, &D_L10_002AEA88);
        node = &vars->node;
        CopyMatrix(&vars->walkMatrix, &moby->matrix);
        node->flags |= 8;
        GU_ClampToFloor__FP4VEC3fPfb((VEC3 *)&moby->matrix.pos, 0.2f, 0, 1);
        node->flags &= ~8;
        Kingpin_Moved__FP4Moby(moby);
        zones = params->zones;
        count = zones->mode;
        if (data->walkSpeed == 0 && vars->zone < count) {
            Moby *zone = zones->params.group->members[vars->zone];

            if (vars->zonePhase == 0) {
                if (zone->params.zone->suspectTrigger != 0
                    && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(zone->params.zone->suspectTrigger, (VEC3 *)&moby->matrix.pos)) {
                    SetActiveState__12StateMachineP5State(&vars->machine, &vars->suspicious);
                    SetWanderCurve__23KingpinState_SuspiciousP5Curve(&vars->suspicious,
                                                                    zone->params.zone->wanderCurve);
                    vars->zonePhase = 1;
                }
            } else if (vars->zonePhase == 1) {
                if (zone->params.zone->waitTrigger != 0
                    && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(zone->params.zone->waitTrigger, (VEC3 *)&moby->matrix.pos)) {
                    SetActiveState__12StateMachineP5State(&vars->machine, &vars->idle);
                    Init__17KingpinState_IdleUiUiP5State(&vars->idle, 2, 0, &vars->walkPath);
                    vars->zonePhase = 0;
                    vars->zone++;
                    SHOW_HELP(D_L10_002AACA8, -0x1B, 1);
                }
            }
        }
    }
}
