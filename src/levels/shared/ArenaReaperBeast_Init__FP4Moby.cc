/* ArenaReaperBeast_Init__FP4Moby -- 1752 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a reaper beast: builds its content, navigation and health, registers every
 * state of its state machine and hands each one the configuration of its variant.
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

typedef struct ArenaPursue {
    State base;
    char pad_0C[0xC];
} ArenaPursue;

typedef struct ArenaRetreat {
    State base;
    char pad_0C[0xC];
} ArenaRetreat;

typedef struct ArenaFireProjectile {
    State base;
    char pad_0C[0x14];
} ArenaFireProjectile;

typedef struct ArenaMoveAndFight {
    State base;
    char pad_0C[0x78];
} ArenaMoveAndFight;

typedef struct ArenaMeleeEtiquette {
    State base;
    char pad_0C[0x4C];
} ArenaMeleeEtiquette;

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

typedef struct ArenaWindUpMeleeConfig {
    char data[0x40];
} ArenaWindUpMeleeConfig;

typedef struct ArenaMeleeEtiquetteConfig {
    char data[0x3C];
} ArenaMeleeEtiquetteConfig;

typedef struct MEAttackConfig {
    char data[0x10];
} MEAttackConfig;

typedef struct ArenaPursueConfig {
    char data[0x18];
} ArenaPursueConfig;

typedef struct ArenaRetreatConfig {
    char data[0x14];
} ArenaRetreatConfig;

typedef struct ArenaSwarmConfig {
    char data[0x1C];
} ArenaSwarmConfig;

typedef struct ArenaMoveAndFightConfig {
    char data[0x20];
} ArenaMoveAndFightConfig;

typedef struct ArenaFireProjectileConfig {
    char data[0x38];
} ArenaFireProjectileConfig;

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

typedef struct ArenaFireProjectileParams {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    unsigned char count;            /* 0x14 */
    unsigned char unk_15;           /* 0x15 */
    unsigned char unk_16;           /* 0x16 */
    unsigned char unk_17;           /* 0x17 */
    float minCos;                   /* 0x18 */
} ArenaFireProjectileParams;

typedef struct Navigate {
    char pad_000[0x34];
    float shot_34;                  /* 0x034 */
    float shot_38;                  /* 0x038 */
    float shot_3C;                  /* 0x03C */
    float shot_40;                  /* 0x040 */
    float shotAttack_44;            /* 0x044 */
    float shotAttack_48;            /* 0x048 */
    unsigned int maxSpikes;         /* 0x04C */
    unsigned char shotCount;        /* 0x050 */
    char pad_051[0xB];
    float shotAngle;                /* 0x05C */
    unsigned char shotFlag;         /* 0x060 */
    unsigned char canFireAcid;      /* 0x061 */
    unsigned char acidFlag;         /* 0x062 */
    char pad_063[0x1];
    float acidAngle;                /* 0x064 */
    float acid_68;                  /* 0x068 */
    float acid_6C;                  /* 0x06C */
    float acidAttack_70;            /* 0x070 */
    float acidAttack_74;            /* 0x074 */
    unsigned char followsPath;      /* 0x078 */
    unsigned char alternatePath;    /* 0x079 */
} Navigate;

class MobyStateMachine;
class ArenaStateMachine;
struct ArenaReaperBeastStates;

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

extern "C" ArenaReaperBeastStates *func_L03_0D0F48(ArenaReaperBeastStates *self);

/* The state machine and every behaviour it can be in. */
struct ArenaReaperBeastStates {
    ArenaReaperBeastStates() { func_L03_0D0F48(this); }

    StateMachine machine;           /* 0x088 */
    ArenaPlayAnim idle;             /* 0x114 */
    ArenaPlayAnim roar;             /* 0x128 */
    ArenaTimedAnim taunt;           /* 0x13C */
    ArenaMelee melee;               /* 0x154 */
    ArenaPursue pursue;             /* 0x170 */
    ArenaRetreat retreat;           /* 0x188 */
    ArenaFireProjectile fireShot;   /* 0x1A0 */
    ArenaFireProjectile fireAcid;   /* 0x1C0 */
    ArenaMoveAndFight moveAndFight; /* 0x1E0 */
    ArenaGetHit getHit;             /* 0x264 */
    ArenaGetHit getHit2;            /* 0x27C */
    ArenaGetHit death;              /* 0x294 */
    ArenaStun porked;               /* 0x2AC */
    ArenaPathFollow pathFollow;     /* 0x2C0 */
    ArenaEnter enterPrison;         /* 0x2E4 */
    ArenaEnter enterCafeteria;      /* 0x310 */
    ArenaEnter enterYard;           /* 0x33C */
    ArenaStun stun;                 /* 0x368 */
};

class ArenaReaperBeastContent : public ArenaEnemyContent {
public:
    ArenaReaperBeastContent() { effects = 0; }
    virtual unsigned int KickoffMoby(Moby *moby, Moby *source, Moby *target, void *data);
    virtual ArenaStateMachine *GetArenaStateMachine();

    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x24];
    NavMeshUserData navData;        /* 0x044 */
    int unk_48;                     /* 0x048 */
    ArenaFireProjectileParams shotParams;/* 0x04C */
    ArenaFireProjectileParams acidParams;/* 0x068 */
    char pad_084[0x4];
    ArenaReaperBeastStates states;    /* 0x088 */
    int effects;                    /* 0x37C */
    char transientData[4];          /* 0x380 */
};

extern "C" const ArenaPathFollowConfig D_L03_002D5840[];
extern "C" const ArenaPathFollowConfig D_L03_002D5800[];
extern "C" const ArenaEnterConfig D_L03_002D57A8[];
extern "C" const ArenaPlayAnimConfig D_L03_002D5638;
extern "C" const ArenaPlayAnimConfig D_L03_003D7610[];
extern "C" const ArenaPlayAnimConfig D_L03_003D75E0[];
extern "C" const ArenaMeleeConfig D_L03_002D5730[];
extern "C" const ArenaPursueConfig D_L03_003D7680[];
extern "C" const ArenaRetreatConfig D_L03_003D76B0[];
extern "C" const ArenaGetHitConfig D_L03_003D7700;
extern "C" const ArenaGetHitConfig D_L03_002D57D8[];
extern "C" const ArenaGetHitConfig D_L03_003D76D8[];
extern "C" const ArenaMoveAndFightConfig D_L03_003D7640[];
extern "C" const ArenaFireProjectileConfig D_L03_002D5650[];
extern "C" const ArenaFireProjectileConfig D_L03_002D56C0[];
extern "C" const ArenaStunConfig D_L03_002D5938;
extern "C" int D_L03_00294F74;
extern "C" float cosf(float x);
extern "C" void ArenaReaperBeast_PostAnimCallback__FP4Moby(Moby *moby);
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
extern "C" void Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(ArenaPathFollow *self, const ArenaPathFollowConfig *config, Navigate *navigate);
extern "C" void Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(ArenaEnter *self, const ArenaEnterConfig *config, Navigate *navigate, State *next, int flag);
extern "C" void Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(ArenaPlayAnim *self, const ArenaPlayAnimConfig *config, int flag);
extern "C" void Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(ArenaMelee *self, const ArenaMeleeConfig *config, State *next, int flag);
extern "C" void Init__11ArenaPursuePC17ArenaPursueConfigP8Navigateb(ArenaPursue *self, const ArenaPursueConfig *config, Navigate *navigate, int flag);
extern "C" void Init__12ArenaRetreatPC18ArenaRetreatConfigP8Navigateb(ArenaRetreat *self, const ArenaRetreatConfig *config, Navigate *navigate, int flag);
extern "C" void Init__11ArenaGetHitPC17ArenaGetHitConfigb(ArenaGetHit *self, const ArenaGetHitConfig *config, int flag);
extern "C" void Init__17ArenaMoveAndFightPC23ArenaMoveAndFightConfigP8Navigateb(ArenaMoveAndFight *self, const ArenaMoveAndFightConfig *config, Navigate *navigate, int flag);
extern "C" void Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(ArenaFireProjectile *self, const ArenaFireProjectileConfig *config, const ArenaFireProjectileParams *params, int flag);
extern "C" void AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(ArenaMoveAndFight *self, State *behavior, float first, float second, int enabled);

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

extern "C" int ArenaReaperBeast_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = (Navigate *)self->params;
    ArenaReaperBeastContent *content = (ArenaReaperBeastContent *)self->state;
    int isBig;
    int variant;
    unsigned int modelHash;

    new (content) ArenaReaperBeastContent;

    isBig = self->type->forms[self->form].modelHash == 0x93DC5219;
    variant = 0;
    if (isBig) {
        variant = 1;
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, 1, 1);
    } else {
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, 1, 0);
    }
    self->flags |= 0x1030;
    self->unk_7A = 2;
    self->anim->postAnimCallback = ArenaReaperBeast_PostAnimCallback__FP4Moby;
    content->unk_48 = 0;

    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->pos);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 1, &content->navData);
    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1);
    InitTransient(&content->link, self);

    modelHash = self->type->forms[self->form].modelHash;
    content->health = ENEMYSTATS_GetHealth__FUiUib(modelHash, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

    Add__12StateMachineP5State(&content->states.machine, &content->states.enterPrison.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterCafeteria.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterYard.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.death.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit2.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.porked.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.stun.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.fireShot.base);
    if (navigate->canFireAcid)
        Add__12StateMachineP5State(&content->states.machine, &content->states.fireAcid.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.idle.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.moveAndFight.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.taunt.anim.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.roar.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.pursue.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.melee.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.retreat.base);
    if (navigate->followsPath) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.pathFollow.base);
        if (navigate->alternatePath)
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(&content->states.pathFollow, &D_L03_002D5840[variant], navigate);
        else
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(&content->states.pathFollow, &D_L03_002D5800[variant], navigate);
    }

    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterPrison, &D_L03_002D57A8[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterCafeteria, &D_L03_002D57A8[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterYard, &D_L03_002D57A8[variant], navigate, 0, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.idle, &D_L03_002D5638, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.taunt.anim, &D_L03_003D7610[variant], 1);
    ResetTimer(&content->states.taunt);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.roar, &D_L03_003D75E0[variant], 1);
    Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(&content->states.melee, &D_L03_002D5730[variant], &content->states.retreat.base, 1);
    Init__11ArenaPursuePC17ArenaPursueConfigP8Navigateb(&content->states.pursue, &D_L03_003D7680[variant], navigate, 1);
    Init__12ArenaRetreatPC18ArenaRetreatConfigP8Navigateb(&content->states.retreat, &D_L03_003D76B0[variant], navigate, 1);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.death, &D_L03_003D7700, 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.getHit, &D_L03_002D57D8[variant], 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.getHit2, &D_L03_003D76D8[variant], 0);
    SetStunConfig(&content->states.porked, 0);
    SetStunConfig(&content->states.stun, &D_L03_002D5938);
    Init__17ArenaMoveAndFightPC23ArenaMoveAndFightConfigP8Navigateb(&content->states.moveAndFight, &D_L03_003D7640[variant], navigate, 1);

    content->shotParams.unk_00 = 0;
    content->shotParams.unk_04 = navigate->shot_34;
    content->shotParams.unk_08 = navigate->shot_38;
    content->shotParams.unk_0C = navigate->shot_3C;
    content->shotParams.unk_10 = navigate->shot_40;
    content->shotParams.count = navigate->shotCount;
    content->shotParams.unk_15 = navigate->shotFlag != 0;
    content->shotParams.unk_16 = 0;
    content->shotParams.unk_17 = 0;
    content->shotParams.minCos = cosf(navigate->shotAngle * 3.14159274f / 180.0f);
    Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(&content->states.fireShot, &D_L03_002D5650[variant], &content->shotParams, 1);
    AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(&content->states.moveAndFight, &content->states.fireShot.base, navigate->shotAttack_44, navigate->shotAttack_48, 0);
    if (navigate->maxSpikes > 6)
        navigate->maxSpikes = 6;

    if (navigate->canFireAcid) {
        content->acidParams.unk_0C = 8.0f;
        content->acidParams.unk_10 = 0.1f;
        content->acidParams.unk_00 = 0;
        content->acidParams.unk_04 = navigate->acid_68;
        content->acidParams.unk_08 = navigate->acid_6C;
        content->acidParams.count = 1;
        content->acidParams.unk_15 = navigate->acidFlag != 0;
        content->acidParams.unk_16 = 0;
        content->acidParams.unk_17 = 0;
        content->acidParams.minCos = cosf(navigate->acidAngle * 3.14159274f / 180.0f);
        Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(&content->states.fireAcid, &D_L03_002D56C0[variant], &content->acidParams, 1);
        AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(&content->states.moveAndFight, &content->states.fireAcid.base, navigate->acidAttack_70, navigate->acidAttack_74, 0);
    }

    Init__17ArenaStateMachineP4Moby(&content->states.machine, self);
    Setup__12StateMachinePvi(&content->states.machine, content->transientData, D_L03_00294F74);
    content->effects = 0;
    return 1;
}
