/* SensorDog_Init__FP4Moby -- 932 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a sensor dog up: its head joint, springs, navigation, world grid link,
 * health and state machine, and hands it to its enemy wave or spawns it at once.
 * Fails when the dog has no path.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby Moby;

typedef struct AnimMixer {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);       /* 0xB0 */
    void (*modifyJoints)(Moby *moby);   /* 0xB4 */
} AnimMixer;

typedef struct Navigate {
    char pad_00[0x10];
    int unk_10;                     /* 0x10 */
    char pad_14[0x20];
} Navigate;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct SensorDogPvars {
    Navigate navigate;              /* 0x00 */
    int path;                       /* 0x34 */
    char pad_38[0x10];
    MobyLink wave;                  /* 0x48 */
    unsigned char useNavMesh;       /* 0x4C */
    char pad_4D[0xB];
    int unk_58;                     /* 0x58 */
} SensorDogPvars;

struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[8];
    AnimMixer *mixer;               /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x1C];
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Manipulator {
    char pad_00[0x24];
    VEC3 scale;                     /* 0x24 */
    char pad_30[4];
} Manipulator;

typedef struct Spring { char pad_00[0x3C]; } Spring;
typedef struct TangleVineTrap { State base; char pad_0C[8]; } TangleVineTrap;
typedef struct KnucklesKnockback { State base; char pad_0C[0x30]; } KnucklesKnockback;

typedef struct Hypnotized {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    void *alert;                    /* 0x10 */
    int unk_14;                     /* 0x14 */
} Hypnotized;

typedef struct SensorDogContent {
    float health;                   /* 0x000 */
    const void *vtable;             /* 0x004 */
    WorldGridIntersectResult link;  /* 0x008 */
    int unk_10;                     /* 0x010 */
    char pad_14[8];
    char translator[0x68];          /* 0x01C */
    StateMachine machine;           /* 0x084 */
    char pad_98[0xC];
    Spring springs[3];              /* 0x0A4 */
    Manipulator head;               /* 0x158 */
    int effects;                    /* 0x18C */
    State unk_190;                  /* 0x190 */
    State unk_19C;                  /* 0x19C */
    State unk_1A8;                  /* 0x1A8 */
    State unk_1B4;                  /* 0x1B4 */
    State unk_1C0;                  /* 0x1C0 */
    State unk_1CC;                  /* 0x1CC */
    State unk_1D8;                  /* 0x1D8 */
    State unk_1E4;                  /* 0x1E4 */
    State unk_1F0;                  /* 0x1F0 */
    TangleVineTrap trap;            /* 0x1FC */
    Hypnotized hypnotized;          /* 0x210 */
    KnucklesKnockback knockback;    /* 0x228 */
    int navMeshData;                /* 0x264 */
    char transientData[4];          /* 0x268 */
} SensorDogContent;

typedef struct EnemyWaveContent {
    char pad_00[0x68];
    unsigned char count;            /* 0x68 */
} EnemyWaveContent;

/* Room the largest state needs for its temporary data. */
typedef struct TransientSize { int size; } TransientSize;

extern int G_levelId;
extern const char D_L01_002ADC08[];
extern const char D_L01_002ADBB8[];
extern const char D_L01_002ADBD0[];
extern TransientSize D_L01_0026C7CC;
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(Manipulator *manipulator, unsigned int joint, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(AnimMixer *mixer, Manipulator *manipulator);
extern void SensorDog_PostAnimCallback__FP4Moby(Moby *moby);
extern void SensorDog_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void AnimTranslator_Init__FP14AnimTranslatori(void *translator, int count);
extern SensorDogContent *__16SensorDogContent(SensorDogContent *self);
extern void GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(Spring *spring, VEC4 *value, float a, float b, float c);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *data);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(void *data, VEC4 *pos);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *pos, float height, float *floor, int snap);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(TangleVineTrap *self, const void *config, State *next);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(KnucklesKnockback *self, const void *config, Navigate *navigate);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void SensorDog_Spawn__FP4Moby(Moby *moby);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void ConstructContent(SensorDogContent *self)
{
    if (self != 0)
        __16SensorDogContent(self);
}

static __inline__ void InitLink(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->index = 0xFFFF;
}

static __inline__ void InitHypnotized(Hypnotized *self, const void *config, void *alert)
{
    self->config = config;
    self->alert = alert;
    self->unk_14 = 0;
}

static __inline__ void SetMoby(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

/* Hands an enemy to its wave while there is room, or spawns it at once without one. */
static __inline__ void AddToWave(MobyLink *wave, Moby *enemy, void (*spawn)(Moby *))
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(wave, 0)) {
        if (((EnemyWaveContent *)wave->moby->state)->count < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(wave->moby, enemy, spawn);
    } else if (spawn != 0) {
        spawn(enemy);
    }
}

int SensorDog_Init__FP4Moby(Moby *self)
{
    SensorDogContent *content = self->state;
    SensorDogPvars *params = self->params;

    self->unk_78_16 = 2;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&content->head, 0, 4);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &content->head);
    Set(&content->head.scale, 0.8f, 0.8f, 0.8f);
    if (params->path == 0)
        return 0;

    self->mixer->postAnim = SensorDog_PostAnimCallback__FP4Moby;
    self->mixer->modifyJoints = SensorDog_ModifyJointsCallback__FP4Moby;
    AnimTranslator_Init__FP14AnimTranslatori(content->translator, 7);
    ConstructContent(content);
    GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(&content->springs[0], &self->forward, 0.2f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(&content->springs[1], &self->forward, 0.4f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(&content->springs[2], &self->forward, 0.05f, 0.4f, 100000.0f);
    if (params->useNavMesh) {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 1, &content->navMeshData);
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navMeshData, &self->pos);
    } else {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 0, 0);
    }
    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1);
    InitLink(&content->link, self);
    if (params->unk_58 == 0)
        params->unk_58 = params->navigate.unk_10;
    content->unk_10 = 0xFF;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x01E87BBD, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(&content->trap, D_L01_002ADC08, &content->unk_1E4);
    InitHypnotized(&content->hypnotized, D_L01_002ADBB8, 0);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(&content->knockback, D_L01_002ADBD0, &params->navigate);
    Add__12StateMachineP5State(&content->machine, &content->unk_1F0);
    Add__12StateMachineP5State(&content->machine, &content->unk_1D8);
    Add__12StateMachineP5State(&content->machine, &content->unk_1CC);
    Add__12StateMachineP5State(&content->machine, &content->unk_1A8);
    Add__12StateMachineP5State(&content->machine, &content->unk_1B4);
    Add__12StateMachineP5State(&content->machine, &content->unk_1E4);
    Add__12StateMachineP5State(&content->machine, &content->unk_1C0);
    Add__12StateMachineP5State(&content->machine, &content->unk_19C);
    Add__12StateMachineP5State(&content->machine, &content->unk_190);
    Add__12StateMachineP5State(&content->machine, &content->trap.base);
    Add__12StateMachineP5State(&content->machine, &content->hypnotized.base);
    Add__12StateMachineP5State(&content->machine, &content->knockback.base);
    SetMoby(&content->machine, self);
    Setup__12StateMachinePvi(&content->machine, content->transientData, D_L01_0026C7CC.size);

    AddToWave(&params->wave, self, SensorDog_Spawn__FP4Moby);
    content->effects = 0;
    return 1;
}
