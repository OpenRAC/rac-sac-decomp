/* Init__17KingpinState_IdleUiUiP5State -- 316 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up the idle state of the kingpin: how it ends, the delay and the state
 * that follows. In the second type his guards are sent to their places round him.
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
extern VEC3 D_L10_002AEAC8[];
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *matrix, const VEC3 *vector);
extern void ExpatGuard_InvestigatePos__FP4MobyPC4VEC3UibT3(Moby *guard, const VEC3 *position, unsigned int mode, int first, int second);

/* rand() goes up to 2^31. */
static __inline__ float RandomRange(float range, float low)
{
    return (float)rand() * (1.0f / 2147483648.0f) * range + low;
}

static __inline__ Moby **GetGuard(GuardGroup *group, int index)
{
    return &group->guards[index];
}

void Init__17KingpinState_IdleUiUiP5State(KingpinState_Idle *self, unsigned int type, unsigned int delay, struct State *nextState)
{
    IdleData *data = self->context->data;

    data->type = type;
    data->delay = delay;
    data->nextState = nextState;
    data->animTimer = (unsigned int)RandomRange(25.0f, 12.5f);
    if (type == 1) {
        Moby *moby = self->context->moby;
        KingpinParams *params = moby->params;
        unsigned int count = params->group->count;
        unsigned int i;

        for (i = 0; i < count; i++) {
            Moby *guard = *GetGuard(params->group, i);

            if (guard->mode < 2) {
                VEC3 position;

                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&position, moby, &D_L10_002AEAC8[i]);
                ExpatGuard_InvestigatePos__FP4MobyPC4VEC3UibT3(guard, &position, 3, 0, 0);
            }
        }
    }
}
