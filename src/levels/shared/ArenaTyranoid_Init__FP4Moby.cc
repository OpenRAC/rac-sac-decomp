/* ArenaTyranoid_Init__FP4Moby -- 1612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a tyranoid: builds its content, navigation and health, registers every state
 * of its state machine and hands each one the configuration of its variant.
 *
 * The effects are cleared twice, by the constructor and again near the end, as in the
 * retail code.
 */

/* Construction at a given place. */
inline void *operator new(unsigned int, void *place) throw()
{
    return place;
}

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int modelHash;         /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

struct Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short groupMask;       /* 0x74 */
    char pad_76[2];
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int unk_7A : 4;        /* 0x7A */
    unsigned int unk_7A_4 : 12;
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct NavMeshUserData {
    char data[4];
} NavMeshUserData;

typedef struct StateMachine {
    char data[0x8C];
} StateMachine;

/* One behaviour of the enemy; every kind of state derives from it. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct ArenaPlayAnim {
    State base;
    char pad_0C[8];
} ArenaPlayAnim;

/* A taunt that waits for a while before it can play again. */
typedef struct ArenaTimedAnim {
    ArenaPlayAnim anim;
    int timer;
} ArenaTimedAnim;

typedef struct ArenaMelee {
    State base;
    char pad_0C[0x10];
} ArenaMelee;

typedef struct ArenaRushAttack {
    State base;
    char pad_0C[0x18];
} ArenaRushAttack;

typedef struct ArenaGetHit {
    State base;
    char pad_0C[0xC];
} ArenaGetHit;

typedef struct ArenaSwarm {
    State base;
    char pad_0C[0x18];
} ArenaSwarm;

typedef struct ArenaPathFollow {
    State base;
    char pad_0C[0x18];
} ArenaPathFollow;

typedef struct ArenaEnter {
    State base;
    char pad_0C[0x20];
} ArenaEnter;

typedef struct ArenaStunConfig {
    int unk_00;
} ArenaStunConfig;

typedef struct ArenaStun {
    State base;                     /* 0x00 */
    int unk_0C;                     /* 0x0C */
    const ArenaStunConfig *config;  /* 0x10 */
} ArenaStun;

typedef struct ArenaPathFollowConfig {
    char data[0x20];
} ArenaPathFollowConfig;

typedef struct ArenaEnterConfig {
    char data[0x18];
} ArenaEnterConfig;

typedef struct ArenaGetHitConfig {
    char data[0x14];
} ArenaGetHitConfig;

typedef struct ArenaPlayAnimConfig {
    char data[0x18];
} ArenaPlayAnimConfig;

typedef struct ArenaRushAttackConfig {
    char data[0x2C];
} ArenaRushAttackConfig;

typedef struct ArenaMeleeConfig {
    char data[0x3C];
} ArenaMeleeConfig;

typedef struct ArenaSwarmConfig {
    char data[0x1C];
} ArenaSwarmConfig;

typedef struct ArenaRushAttackParams {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    float unk_14;                   /* 0x14 */
    unsigned char unk_18;           /* 0x18 */
    unsigned char unk_19;           /* 0x19 */
    unsigned char unk_1A;           /* 0x1A */
    unsigned char unk_1B;           /* 0x1B */
} ArenaRushAttackParams;

typedef struct Navigate {
    char pad_000[0x38];
    unsigned char canTaunt;         /* 0x038 */
    unsigned char canJeer;          /* 0x039 */
    unsigned char canRush;          /* 0x03A */
    unsigned char rushFlag;         /* 0x03B */
    float rush_3C;                  /* 0x03C */
    float rush_40;                  /* 0x040 */
    float rush_44;                  /* 0x044 */
    float rush_48;                  /* 0x048 */
    unsigned char canSuperRush;     /* 0x04C */
    unsigned char superRushFlag;    /* 0x04D */
    char pad_04E[0x2];
    float superRush_50;             /* 0x050 */
    float superRush_54;             /* 0x054 */
    float superRush_58;             /* 0x058 */
    float superRush_5C;             /* 0x05C */
    unsigned char followsPath;      /* 0x060 */
    unsigned char alternatePath;    /* 0x061 */
} Navigate;

class MobyStateMachine;
class ArenaStateMachine;
struct ArenaTyranoidStates;

/* What the content of every enemy begins with. */
class EnemyContent {
public:
    EnemyContent() {}
    virtual MobyStateMachine *GetEnemyStateMachine();
    virtual void SetCollisionFilter(int keep, int add);
    virtual unsigned int KickoffMoby(Moby *moby, Moby *source, Moby *target, void *data);

    float health;                   /* 0x000 */
};

/* The content of an enemy of the arena. */
class ArenaEnemyContent : public EnemyContent {
public:
    ArenaEnemyContent() {}
    virtual unsigned int KickoffMoby(Moby *moby, Moby *source, Moby *target, void *data);
    virtual ArenaStateMachine *GetArenaStateMachine();
    virtual unsigned char IsSwarmer();
};

extern "C" ArenaTyranoidStates *func_L03_0D9F60(ArenaTyranoidStates *self);

/* The state machine and every behaviour it can be in. */
struct ArenaTyranoidStates {
    ArenaTyranoidStates() { func_L03_0D9F60(this); }

    StateMachine machine;           /* 0x084 */
    ArenaPlayAnim idle;             /* 0x110 */
    ArenaTimedAnim jeer;            /* 0x124 */
    char pad_13C[0x4];
    ArenaTimedAnim taunt;           /* 0x140 */
    ArenaSwarm swarm;               /* 0x158 */
    ArenaMelee melee;               /* 0x17C */
    ArenaRushAttack rush;           /* 0x198 */
    ArenaRushAttack superRush;      /* 0x1BC */
    ArenaGetHit death;              /* 0x1E0 */
    ArenaGetHit getHit;             /* 0x1F8 */
    ArenaStun porked;               /* 0x210 */
    ArenaPathFollow pathFollow;     /* 0x224 */
    ArenaEnter enterPrison;         /* 0x248 */
    ArenaEnter enterCafeteria;      /* 0x274 */
    ArenaEnter enterYard;           /* 0x2A0 */
    ArenaEnter enterShower;         /* 0x2CC */
    State exit;                     /* 0x2F8 */
    char pad_304[0x4];
    ArenaStun stun;                 /* 0x308 */
};

class ArenaTyranoidContent : public ArenaEnemyContent {
public:
    ArenaTyranoidContent() { effects = 0; }
    virtual unsigned int KickoffMoby(Moby *moby, Moby *source, Moby *target, void *data);
    virtual ArenaStateMachine *GetArenaStateMachine();

    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x24];
    NavMeshUserData navData;        /* 0x044 */
    ArenaRushAttackParams rushParams;/* 0x048 */
    ArenaRushAttackParams superRushParams;/* 0x064 */
    char pad_080[0x4];
    ArenaTyranoidStates states;     /* 0x084 */
    int effects;                    /* 0x31C */
    char transientData[4];          /* 0x320 */
};

extern "C" const ArenaRushAttackConfig D_L03_002D6230[];
extern "C" const ArenaRushAttackConfig D_L03_002D6288;
extern "C" const ArenaPlayAnimConfig D_L03_003D87A0[];
extern "C" const ArenaPlayAnimConfig D_L03_002D6218;
extern "C" const ArenaPathFollowConfig D_L03_002D63A0[];
extern "C" const ArenaPathFollowConfig D_L03_002D6360[];
extern "C" const ArenaEnterConfig D_L03_002D62B8[];
extern "C" const ArenaPlayAnimConfig D_L03_002D6200;
extern "C" const ArenaSwarmConfig D_L03_003D87D0[];
extern "C" const ArenaMeleeConfig D_L03_002D62E8[];
extern "C" const ArenaGetHitConfig D_L03_003D8788;
extern "C" const ArenaGetHitConfig D_L03_003D8760[];
extern "C" const ArenaStunConfig D_L03_002D63E0;
extern "C" int D_L03_002951D0;
extern "C" float cosf(float x);
extern "C" void ArenaTyranoid_PostAnimCallback__FP4Moby(Moby *moby);
extern "C" void ResetTimer__13Tyranoid_Jeer(ArenaTimedAnim *self);
extern "C" void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern "C" int G_levelId;
extern "C" void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern "C" int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *data);
extern "C" int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern "C" int GLOBALVARS_IsInReplayMode__Fv(void);
extern "C" float ENEMYSTATS_GetHealth__FUiUib(unsigned int hash, unsigned int level, int replay);
extern "C" void Add__12StateMachineP5State(StateMachine *self, State *state);
extern "C" void Init__17ArenaStateMachineP4Moby(StateMachine *self, Moby *moby);
extern "C" void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern "C" void Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(ArenaRushAttack *self, const ArenaRushAttackConfig *config, Navigate *navigate, const ArenaRushAttackParams *params, State *next, int flag);
extern "C" void Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(ArenaPlayAnim *self, const ArenaPlayAnimConfig *config, int flag);
extern "C" void Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(ArenaPathFollow *self, const ArenaPathFollowConfig *config, Navigate *navigate);
extern "C" void Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(ArenaEnter *self, const ArenaEnterConfig *config, Navigate *navigate, State *next, int flag);
extern "C" void Init__10ArenaSwarmPC16ArenaSwarmConfigP8NavigateP5Stateb(ArenaSwarm *self, const ArenaSwarmConfig *config, Navigate *navigate, State *next, int flag);
extern "C" void Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(ArenaMelee *self, const ArenaMeleeConfig *config, State *next, int flag);
extern "C" void Init__11ArenaGetHitPC17ArenaGetHitConfigb(ArenaGetHit *self, const ArenaGetHitConfig *config, int flag);

static __inline__ void ResetTimer(ArenaTimedAnim *self)
{
    self->timer = 0;
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void SetStunConfig(ArenaStun *self, const ArenaStunConfig *config)
{
    self->config = config;
}

extern "C" int ArenaTyranoid_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = (Navigate *)self->params;
    ArenaTyranoidContent *content = (ArenaTyranoidContent *)self->state;
    int isBig;
    int variant;
    unsigned int modelHash;

    new (content) ArenaTyranoidContent;

    isBig = self->type->forms[self->form].modelHash == 0xB959F1EE;
    variant = 0;
    if (isBig) {
        variant = 1;
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, 1, 1);
    } else {
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, 1, 0);
    }
    self->flags |= 0x1030;
    self->unk_7A = 2;
    self->anim->postAnimCallback = ArenaTyranoid_PostAnimCallback__FP4Moby;

    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->pos);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 1, &content->navData);

    modelHash = self->type->forms[self->form].modelHash;
    content->health = ENEMYSTATS_GetHealth__FUiUib(modelHash, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

    Add__12StateMachineP5State(&content->states.machine, &content->states.enterPrison.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterCafeteria.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.exit);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterYard.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterShower.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.death.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.porked.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.stun.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.idle.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.swarm.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.melee.base);
    if (navigate->canRush) {
        content->rushParams.unk_04 = navigate->rush_48;
        content->rushParams.unk_00 = navigate->rush_44;
        content->rushParams.unk_08 = navigate->rush_48 * 0.25f;
        content->rushParams.unk_0C = navigate->rush_40;
        content->rushParams.unk_10 = cosf(3.14159274f / 18.0f);
        content->rushParams.unk_18 = navigate->rushFlag != 0;
        content->rushParams.unk_14 = navigate->rush_3C;
        content->rushParams.unk_19 = content->rushParams.unk_1B = content->rushParams.unk_1A = 1;
        Add__12StateMachineP5State(&content->states.machine, &content->states.rush.base);
        Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(&content->states.rush, &D_L03_002D6230[variant], navigate, &content->rushParams, 0, 1);
    }
    if (navigate->canSuperRush) {
        content->superRushParams.unk_04 = navigate->superRush_5C;
        content->superRushParams.unk_00 = navigate->superRush_58;
        content->superRushParams.unk_08 = navigate->rush_48 * 0.25f;
        content->superRushParams.unk_0C = navigate->superRush_54;
        content->superRushParams.unk_10 = cosf(3.14159274f / 18.0f);
        content->superRushParams.unk_18 = navigate->superRushFlag != 0;
        content->superRushParams.unk_14 = navigate->superRush_50;
        content->superRushParams.unk_19 = content->superRushParams.unk_1B = content->superRushParams.unk_1A = 1;
        Add__12StateMachineP5State(&content->states.machine, &content->states.superRush.base);
        Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(&content->states.superRush, &D_L03_002D6288, navigate, &content->superRushParams, 0, 1);
    }
    if (navigate->canJeer) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.jeer.anim.base);
        Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.jeer.anim, &D_L03_003D87A0[variant], 1);
        ResetTimer__13Tyranoid_Jeer(&content->states.jeer);
    }
    if (navigate->canTaunt) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.taunt.anim.base);
        Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.taunt.anim, &D_L03_002D6218, 1);
        ResetTimer(&content->states.taunt);
    }
    if (navigate->followsPath) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.pathFollow.base);
        if (navigate->alternatePath)
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(&content->states.pathFollow, &D_L03_002D63A0[variant], navigate);
        else
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(&content->states.pathFollow, &D_L03_002D6360[variant], navigate);
    }

    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterPrison, &D_L03_002D62B8[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterCafeteria, &D_L03_002D62B8[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterYard, &D_L03_002D62B8[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterShower, &D_L03_002D62B8[variant], navigate, 0, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.idle, &D_L03_002D6200, 1);
    Init__10ArenaSwarmPC16ArenaSwarmConfigP8NavigateP5Stateb(&content->states.swarm, &D_L03_003D87D0[variant], navigate, &content->states.melee.base, 1);
    Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(&content->states.melee, &D_L03_002D62E8[variant], 0, 1);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.death, &D_L03_003D8788, 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.getHit, &D_L03_003D8760[variant], 0);
    SetStunConfig(&content->states.porked, 0);
    SetStunConfig(&content->states.stun, &D_L03_002D63E0);

    Init__17ArenaStateMachineP4Moby(&content->states.machine, self);
    Setup__12StateMachinePvi(&content->states.machine, content->transientData, D_L03_002951D0);
    content->effects = 0;
    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1);
    InitTransient(&content->link, self);
    return 1;
}
