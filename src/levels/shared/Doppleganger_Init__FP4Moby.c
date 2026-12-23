/* Doppleganger_Init__FP4Moby -- 2408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a doppelganger: constructs its content, registers and configures the
 * states of its state machine, joins the wave it is linked to and scales its model.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/Amoeboid_Init__FP4Moby.c.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC2 { float x, z; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby Moby;

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                    /* 0x90 */
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
} ApeObj;

typedef struct AnimObject {
    char pad_00[0xC5];
    unsigned char unk_C5;           /* 0xC5 */
} AnimObject;

typedef struct MobyAnim {
    AnimObject *object;             /* 0x00 */
    char pad_04[0xAC];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} MobyAnim;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

/* The part of the wave moby's state that is used here. */
typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count;            /* 0x68 */
} EnemyWaveState;

/* The placed parameters begin with the navigation data. */
typedef struct Navigate {
    char pad_00[0x34];
    Moby *enemyController;          /* 0x34 */
    Moby *unk_38;                   /* 0x38 */
    unsigned char useNavMesh;       /* 0x3C */
    unsigned char canFallApart;     /* 0x3D */
    char pad_3E[2];
    void *path;                     /* 0x40 */
    char pad_44[0x14];
    unsigned char drawDistance;     /* 0x58 */
    char pad_59[7];
    unsigned char unk_60;           /* 0x60 */
    unsigned char hasBombs;         /* 0x61 */
    char pad_62[1];
    unsigned char unk_63;           /* 0x63 */
    float laserUnk_64;              /* 0x64 */
    float laserUnk_68;              /* 0x68 */
    float bombUnk_6C;               /* 0x6C */
    unsigned int bombCount;         /* 0x70 */
    float bombSpread;               /* 0x74 */
    float bombUnk_78;               /* 0x78 */
    float bombUnk_7C;               /* 0x7C */
    MobyLink waveLink;              /* 0x80 */
    unsigned char canBeCaptured;    /* 0x84 */
} Navigate;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    Moby *owner;                    /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct AlertData {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    VEC2 position;                  /* 0x08 */
    int unk_10;                     /* 0x10 */
} AlertData;

typedef struct NavMeshUserData {
    int unk_00;                     /* 0x00 */
} NavMeshUserData;

typedef struct FireProjectileParams {
    int unk_00;                     /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    unsigned char unk_10;           /* 0x10 */
    unsigned char unk_11;           /* 0x11 */
    unsigned char unk_12;           /* 0x12 */
    unsigned char unk_13;           /* 0x13 */
    float cosAngle;                 /* 0x14 */
    unsigned char unk_18;           /* 0x18 */
} FireProjectileParams;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

/* One behaviour of an enemy; every kind of state derives from it. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct ConfigState {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
} ConfigState;

typedef struct FallApart {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} FallApart;

typedef struct Patrol {
    State base;                     /* 0x00 */
    char pad_0C[8];
} Patrol;

typedef struct FireBomb {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
    unsigned int count;             /* 0x18 */
    float spread;                   /* 0x1C */
} FireBomb;

typedef struct FireLaser {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} FireLaser;

typedef struct Melee {
    State base;                     /* 0x00 */
    char pad_0C[4];
    const void *config;             /* 0x10 */
    State *next;                    /* 0x14 */
} Melee;

typedef struct Chase {
    State base;                     /* 0x00 */
    Navigate *navigate;             /* 0x0C */
    const void *config;             /* 0x10 */
    int unk_14;                     /* 0x14 */
    int unk_18;                     /* 0x18 */
    int unk_1C;                     /* 0x1C */
    int unk_20;                     /* 0x20 */
} Chase;

typedef struct GetHitMinor {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    State *next;                    /* 0x10 */
    unsigned char revealed;         /* 0x14 */
} GetHitMinor;

typedef struct GetHitMajor {
    State base;                     /* 0x00 */
    char pad_0C[0x18];
} GetHitMajor;

typedef struct TakeDown {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    unsigned char *enemyIndex;      /* 0x10 */
    Moby *enemyController;          /* 0x14 */
    Moby *unk_18;                   /* 0x18 */
    AlertData *alert;               /* 0x1C */
    Navigate *navigate;             /* 0x20 */
} TakeDown;

typedef struct Knuckles {
    State base;                     /* 0x00 */
    char pad_0C[0x30];
} Knuckles;

typedef struct TangleVineTrap {
    State base;                     /* 0x00 */
    char pad_0C[8];
} TangleVineTrap;

typedef struct Hypnotized {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    AlertData *alert;               /* 0x10 */
    State *next;                    /* 0x14 */
} Hypnotized;

/* The state machine together with its states. */
typedef struct DopplegangerStates {
    StateMachine machine;           /* 0x000 */
    ConfigState disguisedIdle;      /* 0x014 */
    ConfigState revealedIdle;       /* 0x024 */
    ConfigState goDisguise;         /* 0x034 */
    ConfigState goReveal;           /* 0x044 */
    FallApart fallApart;            /* 0x054 */
    Patrol disguisedPatrol;         /* 0x06C */
    Patrol revealedPatrol;          /* 0x080 */
    State suspicious;               /* 0x094 */
    ConfigState disguisedReturn;    /* 0x0A0 */
    ConfigState revealedReturn;     /* 0x0B0 */
    ConfigState attack;             /* 0x0C0 */
    FireBomb fireBomb;              /* 0x0D0 */
    FireLaser fireLaser;            /* 0x0F0 */
    Melee melee;                    /* 0x108 */
    Chase chase;                    /* 0x120 */
    ConfigState respawn;            /* 0x144 */
    ConfigState respawn2;           /* 0x154 */
    GetHitMinor disguisedGetHit;    /* 0x164 */
    GetHitMinor revealedGetHit;     /* 0x17C */
    GetHitMajor getHitMajor;        /* 0x194 */
    ConfigState death;              /* 0x1B8 */
    TakeDown disguisedTakeDown;     /* 0x1C8 */
    TakeDown revealedTakeDown;      /* 0x1EC */
    Knuckles knuckles;              /* 0x210 */
    TangleVineTrap tangleVineTrap;  /* 0x24C */
    Hypnotized hypnotized;          /* 0x260 */
    State capturedClank;            /* 0x278 */
} DopplegangerStates;

typedef struct DopplegangerContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x1C];
    unsigned char enemyIndex;       /* 0x03C */
    unsigned char revealed;         /* 0x03D */
    char pad_03E[2];
    void *effects;                  /* 0x040 */
    AlertData alert;                /* 0x044 */
    NavMeshUserData navData;        /* 0x058 */
    MATRIX4 home;                   /* 0x05C */
    unsigned char hasPath;          /* 0x09C */
    char pad_09D[3];
    FireProjectileParams laserParams;   /* 0x0A0 */
    FireProjectileParams bombParams;    /* 0x0BC */
    unsigned char unk_D8;           /* 0x0D8 */
    char pad_0D9[3];
    DopplegangerStates states;      /* 0x0DC */
    char transient[4];              /* 0x360 */
} DopplegangerContent;

/* Room the state machine needs for the data of its current state. */
typedef struct TransientSize {
    int value;                      /* 0x00 */
} TransientSize;

extern const char _vt$19DopplegangerContent[];
extern const AVec3 _10AVec3Const$ONE;
extern VEC3 g_zeroVec3;
extern int G_levelId;
extern unsigned char g_moby_firstInit;
extern TransientSize D_L19_0027769C;
extern float D_L19_002776A0;
extern const char D_L19_002BA4E8[];
extern const char D_L19_002BA4F0[];
extern const char D_L19_002BA588[];
extern const char D_L19_002BA5A0[];
extern const char D_L19_002BA5B8[];
extern const char D_L19_002BA5D0[];
extern const char D_L19_002BA5E8[];
extern const char D_L19_002BA600[];
extern const char D_L19_002BA610[];
extern const char D_L19_002BA620[];
extern const char D_L19_002BA630[];
extern const char D_L19_002BA640[];
extern const char D_L19_002BA650[];
extern const char D_L19_002BA660[];
extern const char D_L19_002BA688[];
extern const char D_L19_002BA6A8[];
extern const char D_L19_002BA6F8[];
extern const char D_L19_002BA748[];
extern const char D_L19_002BA758[];
extern const char D_L19_002BA768[];
extern const char D_L19_002BA780[];
extern const char D_L19_002BA788[];
extern const char D_L19_002BA808[];
extern const char D_L19_002BA818[];

extern float cosf(float x);
extern DopplegangerStates *func_L19_0D5420(DopplegangerStates *self);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate,
                                                                      Moby *moby, int type,
                                                                      void *data);
extern void Doppleganger_UpdateMeshGroup__FP4Moby(Moby *moby);
extern void Doppleganger_PostAnimCallback__FP4Moby(Moby *moby);
extern void Doppleganger_Spawn__FP4Moby(Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int HUDHELP_PretendHelpWasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern void Dirty__6ApeObj(ApeObj *object);

extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(TangleVineTrap *self,
                                                                  const void *config, State *next);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(Knuckles *self,
                                                                           const void *config,
                                                                           Navigate *navigate);
extern void Init__23Doppleganger_ReturnHomePC16ReturnHomeConfig(ConfigState *self,
                                                                const void *config);
extern void Init__19Doppleganger_Attack(ConfigState *self);
extern void Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
    State *self, const void *config, const FireProjectileParams *params, int turn);
extern void Init__19Doppleganger_PatrolPC12PatrolConfig(Patrol *self, const void *config);
extern void Init__12PlayAnimTurnPC18PlayAnimTurnConfig(State *self, const void *config);
extern void ResetTimer__22Doppleganger_FallApart(FallApart *self);
extern void InitRevealed__24Doppleganger_GetHitMinorb(GetHitMinor *self, int revealed);
extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(GetHitMajor *self, const void *config,
                                                            State *next);
extern void DGInit__24Doppleganger_GetHitMajorb18MobyDamageStrengthUi(GetHitMajor *self,
                                                                      int revealed, int strength,
                                                                      unsigned int types);

/* Constructs the content in the memory the moby already owns. */
static __inline__ void Construct(DopplegangerContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$19DopplegangerContent;
        self->effects = 0;
        func_L19_0D5420(&self->states);
    }
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void SetVec2(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void InitAlert(AlertData *alert)
{
    alert->unk_10 = 0;
    SetVec2(&alert->position, &g_zeroVec3);
    alert->unk_00 = 0;
    alert->unk_04 = 0;
}

static __inline__ void InitTransient(WorldGridTransientLink *link, Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void InitConfigState(ConfigState *self, const void *config)
{
    self->config = config;
}

static __inline__ void InitHypnotized(Hypnotized *self, const void *config, AlertData *alert,
                                      State *next)
{
    self->config = config;
    self->alert = alert;
    self->next = next;
}

static __inline__ void InitMelee(Melee *self, const void *config, State *next)
{
    self->config = config;
    self->next = next;
}

static __inline__ void InitChase(Chase *self, const void *config, Navigate *navigate)
{
    self->config = config;
    self->navigate = navigate;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
}

static __inline__ void InitGetHit(GetHitMinor *self, const void *config, State *next)
{
    self->config = config;
    self->next = next;
}

static __inline__ void InitTakeDown(TakeDown *self, const void *config, unsigned char *enemyIndex,
                                    Moby *unk_18, Moby *enemyController, AlertData *alert,
                                    Navigate *navigate)
{
    self->config = config;
    self->unk_18 = unk_18;
    self->alert = alert;
    self->enemyController = enemyController;
    self->enemyIndex = enemyIndex;
    self->navigate = navigate;
}

static __inline__ float DegToRad(float degrees)
{
    return degrees * 3.14159265f / 180.0f;
}

static __inline__ void SetupBombs(FireBomb *self, unsigned int count, float spread)
{
    self->count = count;
    self->spread = spread;
}

static __inline__ void SetAnimFlag(MobyAnim *anim, int value)
{
    if (anim != 0 && anim->object != 0)
        anim->object->unk_C5 = value;
}

static __inline__ void SetMoby(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

/* Joins the linked wave while it has room; without a wave the enemy spawns now. */
static __inline__ void JoinWave(MobyLink *link, Moby *moby, void (*spawn)(Moby *))
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        if (((EnemyWaveState *)link->moby->state)->count < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(link->moby, moby, spawn);
    } else if (spawn != 0) {
        spawn(moby);
    }
}

static __inline__ void SetVec(AVec3 *a, float x, float y, float z)
{
    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 { unsigned char value; } Bool8;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ unsigned char IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool8 equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

int Doppleganger_Init__FP4Moby(Moby *self)
{
    DopplegangerContent *content = self->state;
    Navigate *params = self->params;
    StateMachine *machine;

    Construct(content);
    if (params->useNavMesh) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->matrix.row[3]);
        if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 1,
                                                                        &content->navData))
            return 0;
    } else {
        if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 0, 0))
            return 0;
    }
    if (params->unk_38 == 0)
        return 0;
    if (params->enemyController == 0)
        return 0;

    self->unk_78_16 = 2;
    self->flags |= 0x1000;
    self->drawDistance = params->drawDistance;
    self->updateDistance = params->drawDistance;
    if (params->unk_60)
        self->flags |= 0x400;
    content->revealed = self->mode != 0;
    Doppleganger_UpdateMeshGroup__FP4Moby(self);
    CopyMatrix(&content->home, &self->matrix);
    self->anim->postAnim = Doppleganger_PostAnimCallback__FP4Moby;
    InitAlert(&content->alert);
    InitTransient(&content->link, self);
    content->effects = 0;
    content->enemyIndex = 0xFF;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0xDFFC9975, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());
    content->hasPath = params->path != 0;
    content->unk_D8 = 0;

    machine = &content->states.machine;
    Add__12StateMachineP5State(machine, &content->states.respawn.base);
    Add__12StateMachineP5State(machine, &content->states.respawn2.base);
    Add__12StateMachineP5State(machine, &content->states.disguisedIdle.base);
    Add__12StateMachineP5State(machine, &content->states.revealedIdle.base);
    Add__12StateMachineP5State(machine, &content->states.disguisedPatrol.base);
    Add__12StateMachineP5State(machine, &content->states.revealedPatrol.base);
    Add__12StateMachineP5State(machine, &content->states.suspicious);
    Add__12StateMachineP5State(machine, &content->states.disguisedReturn.base);
    Add__12StateMachineP5State(machine, &content->states.revealedReturn.base);
    if (params->canFallApart)
        Add__12StateMachineP5State(machine, &content->states.fallApart.base);
    Add__12StateMachineP5State(machine, &content->states.attack.base);
    if (params->hasBombs)
        Add__12StateMachineP5State(machine, &content->states.fireBomb.base);
    Add__12StateMachineP5State(machine, &content->states.fireLaser.base);
    Add__12StateMachineP5State(machine, &content->states.melee.base);
    Add__12StateMachineP5State(machine, &content->states.chase.base);
    if (params->canBeCaptured)
        Add__12StateMachineP5State(machine, &content->states.capturedClank);
    Add__12StateMachineP5State(machine, &content->states.goDisguise.base);
    Add__12StateMachineP5State(machine, &content->states.goReveal.base);
    Add__12StateMachineP5State(machine, &content->states.disguisedGetHit.base);
    Add__12StateMachineP5State(machine, &content->states.revealedGetHit.base);
    Add__12StateMachineP5State(machine, &content->states.getHitMajor.base);
    Add__12StateMachineP5State(machine, &content->states.death.base);
    Add__12StateMachineP5State(machine, &content->states.tangleVineTrap.base);
    Add__12StateMachineP5State(machine, &content->states.knuckles.base);
    Add__12StateMachineP5State(machine, &content->states.hypnotized.base);
    Add__12StateMachineP5State(machine, &content->states.disguisedTakeDown.base);
    Add__12StateMachineP5State(machine, &content->states.revealedTakeDown.base);

    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(
        &content->states.tangleVineTrap, D_L19_002BA4E8, &content->states.revealedGetHit.base);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(&content->states.knuckles,
                                                                   D_L19_002BA788, params);
    InitHypnotized(&content->states.hypnotized, D_L19_002BA4F0, &content->alert, 0);
    InitConfigState(&content->states.respawn2, D_L19_002BA650);
    InitConfigState(&content->states.respawn, D_L19_002BA640);
    InitMelee(&content->states.melee, D_L19_002BA660, 0);
    InitChase(&content->states.chase, D_L19_002BA688, params);
    Init__23Doppleganger_ReturnHomePC16ReturnHomeConfig(&content->states.disguisedReturn,
                                                        D_L19_002BA630);
    Init__23Doppleganger_ReturnHomePC16ReturnHomeConfig(&content->states.revealedReturn,
                                                        D_L19_002BA620);
    Init__19Doppleganger_Attack(&content->states.attack);

    if (params->hasBombs) {
        content->bombParams.unk_00 = 0;
        content->bombParams.unk_04 = params->bombUnk_6C;
        content->bombParams.unk_08 = params->bombUnk_7C;
        content->bombParams.unk_0C = params->bombUnk_78;
        content->bombParams.cosAngle = cosf(0.157079637f);
        content->bombParams.unk_10 = 1;
        content->bombParams.unk_11 = 1;
        content->bombParams.unk_12 = 0;
        content->bombParams.unk_13 = 0;
        content->bombParams.unk_18 = 0;
        Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
            &content->states.fireBomb.base, D_L19_002BA6F8, &content->bombParams, 0);
        SetupBombs(&content->states.fireBomb, params->bombCount, DegToRad(params->bombSpread));
    }

    content->laserParams.unk_00 = 0;
    content->laserParams.unk_04 = params->laserUnk_64;
    content->laserParams.unk_08 = params->laserUnk_68;
    content->laserParams.unk_0C = 1.5f;
    content->laserParams.cosAngle = cosf(0.157079637f);
    content->laserParams.unk_10 = params->unk_63;
    content->laserParams.unk_11 = 1;
    content->laserParams.unk_12 = 1;
    content->laserParams.unk_13 = 1;
    content->laserParams.unk_18 = 1;
    Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
        &content->states.fireLaser.base, D_L19_002BA6A8, &content->laserParams, 1);

    Init__19Doppleganger_PatrolPC12PatrolConfig(&content->states.disguisedPatrol, D_L19_002BA600);
    Init__19Doppleganger_PatrolPC12PatrolConfig(&content->states.revealedPatrol, D_L19_002BA610);
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.disguisedIdle.base, D_L19_002BA588);
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.revealedIdle.base, D_L19_002BA5B8);
    if (params->canFallApart) {
        Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.fallApart.base, D_L19_002BA5A0);
        ResetTimer__22Doppleganger_FallApart(&content->states.fallApart);
    }
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.goDisguise.base, D_L19_002BA5E8);
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.goReveal.base, D_L19_002BA5D0);
    InitGetHit(&content->states.disguisedGetHit, D_L19_002BA748, 0);
    InitRevealed__24Doppleganger_GetHitMinorb(&content->states.disguisedGetHit, 0);
    InitGetHit(&content->states.revealedGetHit, D_L19_002BA758, 0);
    InitRevealed__24Doppleganger_GetHitMinorb(&content->states.revealedGetHit, 1);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->states.getHitMajor, D_L19_002BA768,
                                                    &content->states.revealedIdle.base);
    DGInit__24Doppleganger_GetHitMajorb18MobyDamageStrengthUi(&content->states.getHitMajor, 1, 3,
                                                              0x2FFFF);
    InitConfigState(&content->states.death, D_L19_002BA780);
    InitTakeDown(&content->states.disguisedTakeDown, D_L19_002BA808, &content->enemyIndex,
                 params->unk_38, params->enemyController, &content->alert, params);
    InitTakeDown(&content->states.revealedTakeDown, D_L19_002BA818, &content->enemyIndex,
                 params->unk_38, params->enemyController, &content->alert, params);

    SetMoby(machine, self);
    Setup__12StateMachinePvi(machine, content->transient, D_L19_0027769C.value);
    SetActiveState__12StateMachineP5State(machine, &content->states.disguisedIdle.base);

    if (G_levelId != 19)
        HUDHELP_PretendHelpWasShown__Fi(-0x169);
    else if (g_moby_firstInit)
        HUDHELP_ForgetHelpWasShown__Fi(-0x169);
    JoinWave(&params->waveLink, self, Doppleganger_Spawn__FP4Moby);

    if (self->object != 0) {
        AVec3 scale;
        AVec3 value;

        SetVec(&value, D_L19_002776A0, D_L19_002776A0, D_L19_002776A0);
        scale.q = value.q;
        SetScale(self->object, &scale);
    }
    SetAnimFlag(self->anim, 1);
    return 1;
}
