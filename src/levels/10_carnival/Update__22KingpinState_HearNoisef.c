/* Update__22KingpinState_HearNoisef -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the reaction of the kingpin to a noise: he listens, turns to the place,
 * then sends his last free guard there, raises the alert and goes on.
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
    unsigned int step;                   /* 0x10 */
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

typedef struct SpringParams {
    float words[4];
} SpringParams;

extern SpringParams D_L10_002AEA88;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void ExpatGuard_InvestigatePos__FP4MobyPC4VEC3UibT3(Moby *guard, const VEC3 *position, unsigned int mode, int first, int second);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *alert, Moby *moby, void *data, int level, const VEC3 *position);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);

static __inline__ int IsNearlyEqual(float a, float b)
{
    if (!(__builtin_fabsf(a - b) <= 0.00001f)) {
        return 0;
    }
    return 1;
}

static __inline__ void PlayAnim(Moby *moby, KingpinVars *vars, int anim)
{
    vars->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.1f, 0, 1, 0.0f);
}

static __inline__ Moby **GetGuard(GuardGroup *group, int index)
{
    return &group->guards[index];
}

void Update__22KingpinState_HearNoisef(KingpinState_HearNoise *self, float dt)
{
    StateContext *context = self->context;
    HearNoiseData *data = context->data;
    Moby *moby = context->moby;
    KingpinParams *params = moby->params;
    KingpinVars *vars = moby->vars;
    unsigned char aligned;
    int i;

    switch (data->step) {
    case 0:
        vars->field_9C = 1;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            PlayAnim(moby, vars, 9);
        }
        if (--data->timer == 0) {
            PlayAnim(moby, vars, 2);
            data->step = 1;
        }
        break;
    case 1:
        aligned = IsNearlyEqual(GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &vars->turnSpeed, &vars->turnAngle, &data->position, &D_L10_002AEA88), 1.0f);
        if (aligned) {
            PlayAnim(moby, vars, 10);
            data->step = 2;
        }
        break;
    case 2:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            for (i = params->group->count - 1; i >= 0; i--) {
                if (vars->guardAlive[i]) {
                    Moby *guard = *GetGuard(params->group, i);

                    if (guard->mode == 0) {
                        ExpatGuard_InvestigatePos__FP4MobyPC4VEC3UibT3(guard, &data->position, 4, 1, vars->field_A1);
                        vars->field_A1 = 0;
                        break;
                    }
                }
            }
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->alert, moby, vars->alertData, 0, 0);
            SetActiveState__12StateMachineP5State(&vars->machine, self->nextState);
        }
        break;
    }
}
