/* Update__17KingpinState_Idlef -- 580 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the idle state of the kingpin: varies his animation from time to time and
 * goes to the next state once the player is near, or once no guard is left behind
 * and a short delay is over.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct StateMachine {
    void *active;
} StateMachine;

typedef struct KingpinVars {
    char pad_00[0x20];
    int anim;                   /* 0x20 */
    char pad_24[0x50];
    float turnSpeed;            /* 0x74 */
    unsigned char suspicious;   /* 0x78 */
    char pad_79[3];
    float noiseTimer;           /* 0x7C */
    char alertData[8];          /* 0x80 */
    float noiseX;               /* 0x88 */
    float noiseZ;               /* 0x8C */
    char pad_90[4];
    float turnAngle;            /* 0x94 */
    unsigned char guardAlive[4]; /* 0x98 */
    unsigned char field_9C;     /* 0x9C */
    char pad_9D[4];
    unsigned char field_A1;     /* 0xA1 */
    char pad_A2[0x46];
    StateMachine machine;       /* 0xE8 */
} KingpinVars;

typedef struct GuardGroup {
    char pad_00[0x45];
    unsigned char count;        /* 0x45 */
    char pad_46[0xE];
    struct Moby **guards;       /* 0x54 */
} GuardGroup;

typedef struct KingpinParams {
    char pad_00[8];
    GuardGroup *group;          /* 0x08 */
    void *trigger;              /* 0x0C */
    struct Moby *alert;         /* 0x10 */
} KingpinParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;              /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    KingpinParams *params;      /* 0x54 */
    KingpinVars *vars;          /* 0x58 */
} Moby;

typedef struct IdleData {
    unsigned int type;          /* 0x00 */
    unsigned int delay;         /* 0x04 */
    struct State *nextState;    /* 0x08 */
    unsigned int animTimer;     /* 0x0C */
} IdleData;

typedef struct StateContext {
    char pad_00[0xC];
    IdleData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct KingpinState_Idle {
    void *vtable;
    StateContext *context;      /* 0x04 */
} KingpinState_Idle;

extern int rand(void);

typedef struct Player {
    char pad_00[0x30];
    VEC3 position;              /* 0x30 */
} Player;

extern Player *g_pActivePlayer;
extern char D_L10_002AAC80[];
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int time, unsigned int flags, int first, int second);
extern int Kingpin_AreNoGuardsLeftBehind__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);

/* rand() goes up to 2^31. */
static __inline__ float RandomUpTo(float limit)
{
    return (float)rand() * (1.0f / 2147483648.0f) * limit;
}

static __inline__ void PlayAnim(Moby *moby, KingpinVars *vars, int anim)
{
    vars->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.1f, 0, 1, 0.0f);
}

#define SHOW_HELP(text, time)                                         \
    do {                                                              \
        HUDHELP_showHelp__FPCciUibT3(text, time, 0xFFFFFFFF, 1, 0);   \
    } while (0)

void Update__17KingpinState_Idlef(KingpinState_Idle *self, float dt)
{
    StateContext *context = self->context;
    Moby *moby = context->moby;
    IdleData *data = context->data;
    KingpinVars *vars = moby->vars;
    KingpinParams *params = moby->params;

    if (vars->anim == 1 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        data->animTimer = (unsigned int)(RandomUpTo(25.0f) + 0.5f * 25.0f);
        PlayAnim(moby, vars, 0);
    } else if ((float)--data->animTimer <= 0.0f) {
        PlayAnim(moby, vars, 1);
    }
    switch (data->type) {
    case 0:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->position)) {
            SHOW_HELP(D_L10_002AAC80, -26);
            SetActiveState__12StateMachineP5State(&vars->machine, data->nextState);
        }
        break;
    case 1:
        break;
    case 2:
        if (Kingpin_AreNoGuardsLeftBehind__FP4Moby(moby)) {
            data->type = 3;
            data->delay = (unsigned int)(RandomUpTo(0.25f * 25.0f) + 0.5f * 25.0f);
        }
        break;
    case 3:
        if (--data->delay == 0) {
            SetActiveState__12StateMachineP5State(&vars->machine, data->nextState);
        }
        break;
    }
}
