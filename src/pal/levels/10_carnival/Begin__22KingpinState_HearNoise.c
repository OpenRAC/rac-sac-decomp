/* Begin__22KingpinState_HearNoise -- 128 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the reaction of the kingpin to a noise: keeps where it came from, sets
 * the timers and plays the listening animation.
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

typedef struct HearNoiseData {
    int timer;                  /* 0x00 */
    VEC3 position;              /* 0x04 */
    int step;                   /* 0x10 */
} HearNoiseData;

typedef struct StateContext {
    char pad_00[0xC];
    HearNoiseData *data;        /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct KingpinState_HearNoise {
    void *vtable;
    StateContext *context;      /* 0x04 */
    int unk_08;
    struct State *nextState;    /* 0x0C */
} KingpinState_HearNoise;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

static __inline__ void SetVector(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void PlayAnim(Moby *moby, KingpinVars *vars, int anim)
{
    vars->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.1f, 0, 1, 0.0f);
}

void Begin__22KingpinState_HearNoise(KingpinState_HearNoise *self)
{
    StateContext *context = self->context;
    HearNoiseData *data = context->data;
    Moby *moby = context->moby;
    KingpinVars *vars = moby->vars;

    data->timer = 50;
    data->step = 0;
    vars->noiseTimer = 5.0f;
    vars->suspicious = 0;
    SetVector(&data->position, vars->noiseX, 0.0f, vars->noiseZ);
    PlayAnim(moby, vars, 7);
}
