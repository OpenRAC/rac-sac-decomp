/* BoltThief_Init__FP4Moby -- 1720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a bolt thief: constructs its content, remembers where it starts,
 * registers the states of its state machine with their configurations and joins
 * the wave it is linked to.
 */

typedef struct VEC2 { float x, z; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
struct Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);        /* 0xB0 */
    void (*modifyJointsCallback)(struct Moby *moby);    /* 0xB4 */
} MobyAnim;

typedef struct ApeObj {
    char pad_00[0x118];
    unsigned int groupMask;         /* 0x118 */
} ApeObj;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    unsigned char unk_47;           /* 0x47 */
    MobyAnim *anim;                 /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short groupMask;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int unk_7A : 4;        /* 0x7A */
    unsigned int unk_7A_4 : 12;
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

/* The part of the wave moby's state that is used here. */
typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count;            /* 0x68 */
} EnemyWaveState;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    Moby *owner;                    /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct NavMeshUserData {
    char pad_00[3];
} NavMeshUserData;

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

typedef struct ConfigData {
    int unk_00;                     /* 0x00 */
} ConfigData;

typedef struct PlayAnimTurn {
    State base;                     /* 0x00 */
    char pad_0C[4];
} PlayAnimTurn;

typedef struct TangleVineTrap {
    State base;                     /* 0x00 */
    char pad_0C[8];
} TangleVineTrap;

typedef struct HypnotizedData {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    VEC2 dir;                       /* 0x08 */
    int unk_10;                     /* 0x10 */
} HypnotizedData;

typedef struct Hypnotized {
    State base;                     /* 0x00 */
    const ConfigData *config;       /* 0x0C */
    HypnotizedData *data;           /* 0x10 */
    State *next;                    /* 0x14 */
} Hypnotized;

typedef struct KnucklesKnockback {
    State base;                     /* 0x00 */
    char pad_0C[0x30];
} KnucklesKnockback;

/* Room a state machine of this enemy needs for the data of its current state. */
typedef struct TransientSize {
    int value;                      /* 0x00 */
} TransientSize;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *unk_34;                   /* 0x34 */
    Moby *unk_38;                   /* 0x38 */
    unsigned char useNavMesh;       /* 0x3C */
    char pad_3D[0x27];
    Moby *unk_64;                   /* 0x64 */
    char pad_68[4];
    MobyLink waveLink;              /* 0x6C */
    char pad_70[0xD];
    unsigned char unk_7D;           /* 0x7D */
    unsigned char unk_7E;           /* 0x7E */
} Navigate;

typedef struct AlertBehaviorData {
    HypnotizedData *hypnotizedData; /* 0x00 */
    const ConfigData *config;       /* 0x04 */
    Moby *unk_08;                   /* 0x08 */
    int unk_0C;                     /* 0x0C */
    State *defensive;               /* 0x10 */
    State *suspicious;              /* 0x14 */
    State *attack;                  /* 0x18 */
} AlertBehaviorData;

typedef struct BoltThief_SuckFace {
    PlayAnimTurn base;                /* 0x00 */
    char pad_10[8];
} BoltThief_SuckFace;

typedef struct BoltThief_LookAround {
    PlayAnimTurn base;                /* 0x00 */
    char pad_10[8];
} BoltThief_LookAround;

typedef struct BoltThief_Patrol {
    State base;                     /* 0x00 */
    char pad_0C[0x4];
} BoltThief_Patrol;

typedef struct AlertSuspicious {
    State base;                     /* 0x00 */
    char pad_0C[0x18];
} AlertSuspicious;

typedef struct AlertDefensive {
    State base;                     /* 0x00 */
    char pad_0C[0x14];
} AlertDefensive;

typedef struct FireProjectileWithTurn {
    State base;                     /* 0x00 */
    char pad_0C[0x14];
} FireProjectileWithTurn;

typedef struct MoveToFirePos {
    State base;                     /* 0x00 */
    Navigate *navigate;             /* 0x0C */
    const ConfigData *config;       /* 0x10 */
    int unk_14;                     /* 0x14 */
    int unk_18;                     /* 0x18 */
    int unk_1C;                     /* 0x1C */
} MoveToFirePos;

typedef struct BoltThief_Attack {
    State base;                     /* 0x00 */
    char pad_0C[0x4];
} BoltThief_Attack;

typedef struct AlertState {
    State base;                     /* 0x00 */
    const ConfigData *config;       /* 0x0C */
    unsigned char *slot;            /* 0x10 */
    Moby *unk_14;                   /* 0x14 */
    Moby *unk_18;                   /* 0x18 */
    HypnotizedData *data;           /* 0x1C */
    Navigate *navigate;             /* 0x20 */
} AlertState;

typedef struct GetHitState {
    State base;                     /* 0x00 */
    const ConfigData *config;       /* 0x0C */
    State *next;                    /* 0x10 */
} GetHitState;

typedef struct BasicKnockback {
    State base;                     /* 0x00 */
    char pad_0C[0x3C];
} BasicKnockback;

typedef struct ConfigState {
    State base;                     /* 0x00 */
    const ConfigData *config;       /* 0x0C */
} ConfigState;

typedef struct BoltThiefStates {
    StateMachine machine;           /* 0x000 */
    PlayAnimTurn turn;              /* 0x014 */
    BoltThief_SuckFace suckFace;    /* 0x024 */
    BoltThief_LookAround lookAround;    /* 0x03C */
    PlayAnimTurn turn2;             /* 0x054 */
    State unk_064;                  /* 0x064 */
    BoltThief_Patrol patrol;        /* 0x070 */
    PlayAnimTurn turn3;             /* 0x080 */
    AlertSuspicious suspicious;     /* 0x090 */
    AlertDefensive defensive;       /* 0x0B4 */
    FireProjectileWithTurn fire;    /* 0x0D4 */
    State unk_0F4;                  /* 0x0F4 */
    State unk_100;                  /* 0x100 */
    MoveToFirePos moveToFirePos;    /* 0x10C */
    BoltThief_Attack attack;        /* 0x12C */
    State unk_13C;                  /* 0x13C */
    AlertState alert;               /* 0x148 */
    GetHitState getHit;             /* 0x16C */
    GetHitState getHitHard;         /* 0x180 */
    BasicKnockback knockback;       /* 0x194 */
    KnucklesKnockback knucklesKnockback;    /* 0x1DC */
    ConfigState unk_218;            /* 0x218 */
    State unk_228;                  /* 0x228 */
    TangleVineTrap tangleVineTrap;  /* 0x234 */
    Hypnotized hypnotized;          /* 0x248 */
    State unk_260;                  /* 0x260 */
    State unk_26C;                  /* 0x26C */
} BoltThiefStates;

typedef struct BoltThiefContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x1C];
    unsigned char alertSlot;        /* 0x03C */
    unsigned char unk_03D;          /* 0x03D */
    int effects;                    /* 0x040 */
    HypnotizedData hypnotizedData;  /* 0x044 */
    AlertBehaviorData alertData;    /* 0x058 */
    NavMeshUserData navData;        /* 0x074 */
    MATRIX4 home;                   /* 0x078 */
    int unk_0B8;                    /* 0x0B8 */
    int unk_0BC;                    /* 0x0BC */
    int unk_0C0;                    /* 0x0C0 */
    int unk_0C4;                    /* 0x0C4 */
    unsigned char unk_0C8;          /* 0x0C8 */
    unsigned char unk_0C9;          /* 0x0C9 */
    unsigned char unk_0CA;          /* 0x0CA */
    float unk_0CC;                  /* 0x0CC */
    BoltThiefStates states;         /* 0x0D0 */
    char transientData[4];          /* 0x348 */
} BoltThiefContent;

extern const char _vt$16BoltThiefContent[];
extern const ConfigData D_L16_002B7790;
extern const ConfigData D_L16_002B7798;
extern const ConfigData D_L16_002B7860;
extern const ConfigData D_L16_002B7878;
extern const ConfigData D_L16_002B7888;
extern const ConfigData D_L16_002B78A0;
extern const ConfigData D_L16_002B78B8;
extern const ConfigData D_L16_002B78D0;
extern const ConfigData D_L16_002B78E8;
extern const ConfigData D_L16_002B7948;
extern const ConfigData D_L16_002B7958;
extern const ConfigData D_L16_002B7968;
extern const ConfigData D_L16_002B79A0;
extern const ConfigData D_L16_002B79A8;
extern const ConfigData D_L16_002B79D0;
extern const ConfigData D_L16_002B79E0;
extern const ConfigData D_L16_003B9080;
extern const ConfigData D_L16_003B9098;
extern const ConfigData D_L16_003B90B8;
extern TransientSize D_L16_00275DC4;
extern int G_levelId;
extern VEC3 g_zeroVec3;

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int hash, unsigned int level, int replay);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby,
                                                                      int type, void *data);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void Init__12PlayAnimTurnPC18PlayAnimTurnConfig(PlayAnimTurn *self, const ConfigData *config);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(TangleVineTrap *self,
                                                                  const ConfigData *config,
                                                                  State *next);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(
    KnucklesKnockback *self, const ConfigData *config, Navigate *navigate);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*callback)(Moby *));
extern BoltThiefStates *func_L16_0C7848(BoltThiefStates *self);
extern void BoltThief_PostAnimCallback__FP4Moby(Moby *moby);
extern void BoltThief_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void BoltThief_Spawn__FP4Moby(Moby *moby);
extern void ResetTimer__18BoltThief_SuckFace(BoltThief_SuckFace *self);
extern void ResetTimer__20BoltThief_LookAround(BoltThief_LookAround *self);
extern void Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(
    AlertSuspicious *self, const ConfigData *config, AlertBehaviorData *data, Navigate *navigate,
    Moby *controller, unsigned char *slot, int flag);
extern void Init__14AlertDefensivePC20AlertDefensiveConfigP17AlertBehaviorDataP8NavigateP4Mobyb(
    AlertDefensive *self, const ConfigData *config, AlertBehaviorData *data, Navigate *navigate,
    Moby *controller, int flag);
extern void Init__16BoltThief_Patrol(BoltThief_Patrol *self);
extern void Init__16BoltThief_Attack(BoltThief_Attack *self);
extern void Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
    FireProjectileWithTurn *self, const ConfigData *config, const ConfigData *params, int turn);
extern void Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State(
    BasicKnockback *self, const ConfigData *config, Navigate *navigate, State *next);

/* Constructs the content in the memory the moby already owns. */
static __inline__ void ConstructContent(BoltThiefContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$16BoltThiefContent;
        self->effects = 0;
        func_L16_0C7848(&self->states);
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

static __inline__ void CopyGroundVector(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void InitHypnotizedData(HypnotizedData *self, const VEC3 *dir)
{
    self->unk_10 = 0;
    CopyGroundVector(&self->dir, dir);
    self->unk_00 = 0.0f;
    self->unk_04 = 0.0f;
}

static __inline__ void InitTransient(WorldGridTransientLink *link, Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void SetMoby(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

static __inline__ void InitHypnotized(Hypnotized *self, const ConfigData *config,
                                      HypnotizedData *data, State *next)
{
    self->config = config;
    self->data = data;
    self->next = next;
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

static __inline__ void InitAlertData(AlertBehaviorData *self, const ConfigData *config,
                                     HypnotizedData *data, Navigate *navigate, State *suspicious,
                                     State *defensive, State *attack)
{
    self->suspicious = suspicious;
    self->config = config;
    self->defensive = defensive;
    self->attack = attack;
    self->hypnotizedData = data;
    self->unk_08 = navigate->unk_38;
}

static __inline__ void InitMoveToFirePos(MoveToFirePos *self, const ConfigData *config,
                                         Navigate *navigate)
{
    self->navigate = navigate;
    self->config = config;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_1C = 0;
}

static __inline__ void InitAlert(AlertState *self, const ConfigData *config, unsigned char *slot,
                                 Moby *unk_18, Moby *unk_14, HypnotizedData *data, Navigate *navigate)
{
    self->config = config;
    self->unk_14 = unk_14;
    self->unk_18 = unk_18;
    self->slot = slot;
    self->navigate = navigate;
    self->data = data;
}

static __inline__ void InitGetHit(GetHitState *self, const ConfigData *config, State *next)
{
    self->config = config;
    self->next = next;
}

static __inline__ void InitConfigState(ConfigState *self, const ConfigData *config)
{
    self->config = config;
}

int BoltThief_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = self->params;
    BoltThiefContent *content = self->state;

    ConstructContent(content);

    if (navigate->useNavMesh && self->mode != 4) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->matrix.row[3]);
        if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 1,
                                                                        &content->navData))
            return 0;
    } else {
        if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 0, 0))
            return 0;
    }
    if (navigate->unk_38 == 0)
        return 0;
    if (navigate->unk_34 == 0)
        return 0;

    self->unk_7A = 2;
    self->flags |= 0x1000;
    self->updateDistance = self->drawDistance = 50;
    content->unk_0C4 = 1;
    content->unk_0CC = 3.0f;
    content->unk_0B8 = 0;
    content->unk_0BC = 0;
    content->unk_0C0 = 0;
    content->unk_03D = 0;
    content->unk_0C8 = 0;
    content->unk_0C9 = 0;
    content->unk_0CA = 0;
    CopyMatrix(&content->home, &self->matrix);
    self->anim->postAnimCallback = BoltThief_PostAnimCallback__FP4Moby;
    self->anim->modifyJointsCallback = BoltThief_ModifyJointsCallback__FP4Moby;
    InitHypnotizedData(&content->hypnotizedData, &g_zeroVec3);
    InitTransient(&content->link, self);
    content->effects = 0;
    content->alertSlot = 0xFF;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x0CAD4AF1, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());

    InitAlertData(&content->alertData, &D_L16_002B79E0, &content->hypnotizedData, navigate,
                  &content->states.suspicious.base, &content->states.defensive.base,
                  &content->states.attack.base);

    Add__12StateMachineP5State(&content->states.machine, &content->states.turn3.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.unk_228);
    Add__12StateMachineP5State(&content->states.machine, &content->states.unk_13C);
    Add__12StateMachineP5State(&content->states.machine, &content->states.unk_260);
    Add__12StateMachineP5State(&content->states.machine, &content->states.turn.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.suckFace.base.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.lookAround.base.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.unk_0F4);
    Add__12StateMachineP5State(&content->states.machine, &content->states.patrol.base);
    if (!navigate->unk_7D)
        Add__12StateMachineP5State(&content->states.machine, &content->states.unk_100);
    Add__12StateMachineP5State(&content->states.machine, &content->states.unk_064);
    Add__12StateMachineP5State(&content->states.machine, &content->states.suspicious.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.defensive.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.attack.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.fire.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.moveToFirePos.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.turn2.base);
    if (navigate->unk_7E)
        Add__12StateMachineP5State(&content->states.machine, &content->states.unk_26C);
    Add__12StateMachineP5State(&content->states.machine, &content->states.knockback.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHitHard.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.unk_218.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.knucklesKnockback.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.tangleVineTrap.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.hypnotized.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.alert.base);

    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(
        &content->states.tangleVineTrap, &D_L16_002B7790, &content->states.getHit.base);
    InitHypnotized(&content->states.hypnotized, &D_L16_002B7798, &content->hypnotizedData, 0);
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.turn, &D_L16_002B7888);
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.turn2, &D_L16_003B9080);
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.turn3, &D_L16_002B78A0);
    Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(
        &content->states.suspicious, &D_L16_002B7860, &content->alertData, navigate,
        navigate->unk_34, &content->alertSlot, 0);
    Init__14AlertDefensivePC20AlertDefensiveConfigP17AlertBehaviorDataP8NavigateP4Mobyb(
        &content->states.defensive, &D_L16_002B7878, &content->alertData, navigate,
        navigate->unk_64, 0);
    InitMoveToFirePos(&content->states.moveToFirePos, &D_L16_003B90B8, navigate);
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.suckFace.base, &D_L16_002B78B8);
    ResetTimer__18BoltThief_SuckFace(&content->states.suckFace);
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.lookAround.base, &D_L16_002B78D0);
    ResetTimer__20BoltThief_LookAround(&content->states.lookAround);
    InitAlert(&content->states.alert, &D_L16_002B79D0, &content->alertSlot, navigate->unk_38,
              navigate->unk_34, &content->hypnotizedData, navigate);
    Init__16BoltThief_Patrol(&content->states.patrol);
    Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
        &content->states.fire, &D_L16_002B78E8, &D_L16_003B9098, 1);
    Init__16BoltThief_Attack(&content->states.attack);
    Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State(
        &content->states.knockback, &D_L16_002B7968, navigate, 0);
    InitGetHit(&content->states.getHit, &D_L16_002B7958, 0);
    InitGetHit(&content->states.getHitHard, &D_L16_002B7948, 0);
    InitConfigState(&content->states.unk_218, &D_L16_002B79A0);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(
        &content->states.knucklesKnockback, &D_L16_002B79A8, navigate);

    SetMoby(&content->states.machine, self);
    Setup__12StateMachinePvi(&content->states.machine, content->transientData,
                             D_L16_00275DC4.value);

    JoinWave(&navigate->waveLink, self, BoltThief_Spawn__FP4Moby);
    return 1;
}
