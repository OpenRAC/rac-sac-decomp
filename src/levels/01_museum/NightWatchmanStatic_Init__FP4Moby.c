/* NightWatchmanStatic_Init__FP4Moby -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the stationary night watchman's content, sets up its idle state that
 * throws sensor dogs, its animation callbacks and its reticle.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef struct State {
    struct State *next;             /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *owner;                    /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct DogThrowingIdle {
    State base;                     /* 0x00 */
    char pad_0C[0x34];
} DogThrowingIdle;

typedef struct DogThrowingIdleConfig DogThrowingIdleConfig;
typedef struct ReticleParams ReticleParams;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct NightWatchmanStaticContent {
    int unk_00;
    const void *vtbl;               /* 0x04 */
    char pad_08[0x50];
    VEC4 unk_58;                    /* 0x58 */
    char pad_68[0x14];
    StateMachine machine;           /* 0x7C */
    DogThrowingIdle idle;           /* 0x90 */
    Reticle reticle;                /* 0xD0 */
    int unk_F8;                     /* 0xF8 */
    char transientData[4];          /* 0xFC */
} NightWatchmanStaticContent;

typedef struct NightWatchmanStaticParams {
    int unk_00;                     /* 0x00 */
    Moby *dog;                      /* 0x04 */
    int unk_08;
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    float unk_14;                   /* 0x14 */
    float unk_18;                   /* 0x18 */
    Moby *unk_1C;                   /* 0x1C */
} NightWatchmanStaticParams;

typedef struct Animation {
    char pad_00[0xB0];
    void (*postAnim)(Moby *);       /* 0xB0 */
    void (*modifyJoints)(Moby *);   /* 0xB4 */
} Animation;

struct Moby {
    char pad_00[0x48];
    Animation *animation;           /* 0x48 */
    char pad_4C[8];
    NightWatchmanStaticParams *params; /* 0x54 */
    NightWatchmanStaticContent *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    char pad_70[4];
    unsigned short drawFlags;       /* 0x74 */
};

extern const char _vt$12EnemyContent[];
extern const char _vt$5State[];
extern const char _vt$15DogThrowingIdle[];
extern DogThrowingIdleConfig G_nightWatchmanSharedDefaultIdleConfig;
extern int D_L01_0026C718;
extern const ReticleParams D_L01_002AD750;
extern StateMachine *__12StateMachine(StateMachine *self);
extern void NightWatchmanShared_Init__FP4Moby(Moby *moby);
extern unsigned int Spawner_CreateTemplate__FP4Moby(Moby *moby);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Init__15DogThrowingIdleP21DogThrowingIdleConfigUiffffP4Moby(DogThrowingIdle *self,
    DogThrowingIdleConfig *config, unsigned int dogTemplate, float a, float b, float c, float d, Moby *moby);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void NightWatchmanStatic_PostAnimCallback__FP4Moby(Moby *moby);
extern void NightWatchmanStatic_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(Reticle *reticle, int type, unsigned int a,
    unsigned int b, const ReticleParams *params);

static __inline__ void SetVec4(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ State *ConstructState(State *self)
{
    self->vtbl = _vt$5State;
    self->next = 0;
    self->machine = 0;
    return self;
}

static __inline__ DogThrowingIdle *ConstructIdle(DogThrowingIdle *self)
{
    ConstructState(&self->base);
    self->base.vtbl = _vt$15DogThrowingIdle;
    return self;
}

static __inline__ NightWatchmanStaticContent *Construct(NightWatchmanStaticContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$12EnemyContent;
        SetVec4(&self->unk_58, 0.0f, 0.0f, 0.0f, 1.0f);
        self->vtbl = _vt$12EnemyContent;
        __12StateMachine(&self->machine);
        ConstructIdle(&self->idle);
        self->unk_F8 = 0;
    }
    return self;
}

int NightWatchmanStatic_Init__FP4Moby(Moby *self)
{
    NightWatchmanStaticParams *params = self->params;
    NightWatchmanStaticContent *state = Construct(self->state);
    StateMachine *machine;
    unsigned int dogTemplate;

    NightWatchmanShared_Init__FP4Moby(self);
    if (params->unk_00 == 0) {
        return 0;
    }
    if (params->dog != 0) {
        dogTemplate = Spawner_CreateTemplate__FP4Moby(params->dog);
    } else {
        dogTemplate = 0xFFFFFFFF;
    }
    machine = &state->machine;
    machine->moby = self;
    Add__12StateMachineP5State(machine, &state->idle.base);
    Init__15DogThrowingIdleP21DogThrowingIdleConfigUiffffP4Moby(&state->idle,
        &G_nightWatchmanSharedDefaultIdleConfig, dogTemplate, params->unk_0C, params->unk_10, params->unk_14,
        params->unk_18, params->unk_1C);
    Setup__12StateMachinePvi(machine, state->transientData, D_L01_0026C718);
    self->animation->postAnim = NightWatchmanStatic_PostAnimCallback__FP4Moby;
    self->animation->modifyJoints = NightWatchmanStatic_ModifyJointsCallback__FP4Moby;
    self->drawFlags = 8;
    self->flags |= 0x40000;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticle, 7, 0x106, 0, &D_L01_002AD750);
    state->unk_F8 = 0;
    self->color = 0xFFAAAAAA;
    return 1;
}
