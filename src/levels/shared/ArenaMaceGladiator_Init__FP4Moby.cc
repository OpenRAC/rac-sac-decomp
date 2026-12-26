/* ArenaMaceGladiator_Init__FP4Moby -- 1628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a mace gladiator: builds its content, navigation and health, registers
 * every state of its state machine and hands each one the configuration of its variant.
 * The retail code also clears the configuration of the porked state twice.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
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

typedef struct NavMeshUserData { char data[4]; } NavMeshUserData;
typedef struct StateMachine { char data[0x8C]; } StateMachine;

/* One behaviour of the enemy; every kind of state derives from it. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;
typedef struct ArenaPlayAnim { State base; char pad_0C[8]; } ArenaPlayAnim;
/* A taunt that waits for a while before it can play again. */
typedef struct ArenaTimedAnim { ArenaPlayAnim anim; int timer; } ArenaTimedAnim;
typedef struct ArenaMelee { State base; char pad_0C[0x10]; } ArenaMelee;
typedef struct ArenaRushAttack { State base; char pad_0C[0x18]; } ArenaRushAttack;
typedef struct ArenaPursue { State base; char pad_0C[0xC]; } ArenaPursue;
typedef struct ArenaRetreat { State base; char pad_0C[0xC]; } ArenaRetreat;
typedef struct ArenaFireProjectile { State base; char pad_0C[0x14]; } ArenaFireProjectile;
typedef struct ArenaMoveAndFight { State base; char pad_0C[0x78]; } ArenaMoveAndFight;
typedef struct ArenaMeleeEtiquette { State base; char pad_0C[0x4C]; } ArenaMeleeEtiquette;
typedef struct ArenaGetHit { State base; char pad_0C[0xC]; } ArenaGetHit;
typedef struct ArenaSwarm { State base; char pad_0C[0xC]; } ArenaSwarm;
typedef struct ArenaPathFollow { State base; char pad_0C[0x18]; } ArenaPathFollow;
typedef struct ArenaEnter { State base; char pad_0C[0x20]; } ArenaEnter;
typedef struct ArenaStunConfig { int unk_00; } ArenaStunConfig;
typedef struct ArenaStun {
    State base;                     /* 0x00 */
    int unk_0C;                     /* 0x0C */
    const ArenaStunConfig *config;  /* 0x10 */
} ArenaStun;
typedef struct ArenaPathFollowConfig { char data[0x20]; } ArenaPathFollowConfig;
typedef struct ArenaEnterConfig { char data[0x18]; } ArenaEnterConfig;
typedef struct ArenaGetHitConfig { char data[0x14]; } ArenaGetHitConfig;
typedef struct ArenaPlayAnimConfig { char data[0x18]; } ArenaPlayAnimConfig;
typedef struct ArenaRushAttackConfig { char data[0x2C]; } ArenaRushAttackConfig;
typedef struct ArenaMeleeConfig { char data[0x3C]; } ArenaMeleeConfig;
typedef struct ArenaWindUpMeleeConfig { char data[0x40]; } ArenaWindUpMeleeConfig;
typedef struct ArenaMeleeEtiquetteConfig { char data[0x3C]; } ArenaMeleeEtiquetteConfig;
typedef struct MEAttackConfig { char data[0x10]; } MEAttackConfig;
typedef struct ArenaPursueConfig { char data[0x18]; } ArenaPursueConfig;
typedef struct ArenaRetreatConfig { char data[0x14]; } ArenaRetreatConfig;
typedef struct ArenaSwarmConfig { char data[0x1C]; } ArenaSwarmConfig;
typedef struct ArenaMoveAndFightConfig { char data[0x20]; } ArenaMoveAndFightConfig;
typedef struct ArenaFireProjectileConfig { char data[0x38]; } ArenaFireProjectileConfig;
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
    char pad_000[0x38];
    unsigned char canJump;          /* 0x038 */
    unsigned char followsPath;      /* 0x039 */
    unsigned char alternatePath;    /* 0x03A */
} Navigate;
struct ArenaMaceGladiatorStates;
extern "C" ArenaMaceGladiatorStates *func_L03_0CAC20(ArenaMaceGladiatorStates *self);

/* The state machine and every behaviour it can be in. */
struct ArenaMaceGladiatorStates {
    ArenaMaceGladiatorStates() { func_L03_0CAC20(this); }

    StateMachine machine;           /* 0x000 */
    ArenaPlayAnim playAnim;         /* 0x08C */
    ArenaPlayAnim playAnim2;        /* 0x0A0 */
    ArenaMeleeEtiquette etiquette;  /* 0x0B4 */
    ArenaPlayAnim idle;             /* 0x10C */
    ArenaMelee melee;               /* 0x120 */
    ArenaMelee slam;                /* 0x13C */
    ArenaMelee superSlam;           /* 0x158 */
    ArenaRushAttack jumpSlam;       /* 0x174 */
    char pad_198[0x8];
    ArenaRushAttack chargeSlam;     /* 0x1A0 */
    ArenaGetHit death;              /* 0x1C4 */
    ArenaGetHit getHit;             /* 0x1DC */
    ArenaGetHit getHit2;            /* 0x1F4 */
    ArenaStun porked;               /* 0x20C */
    ArenaGetHit getHit3;            /* 0x220 */
    ArenaPathFollow pathFollow;     /* 0x238 */
    ArenaEnter enterPrison;         /* 0x25C */
    ArenaEnter enterCafeteria;      /* 0x288 */
    ArenaEnter enterYard;           /* 0x2B4 */
    ArenaEnter enterShower;         /* 0x2E0 */
    ArenaStun stun;                 /* 0x30C */
};

class MobyStateMachine;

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
    virtual StateMachine *GetArenaStateMachine();
    virtual unsigned char IsSwarmer();
};

class ArenaMaceGladiatorContent : public ArenaEnemyContent {
public:
    ArenaMaceGladiatorContent() { effects = 0; }
    virtual unsigned int KickoffMoby(Moby *moby, Moby *source, Moby *target, void *data);
    virtual StateMachine *GetArenaStateMachine();

    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x8];
    NavMeshUserData navData;        /* 0x028 */
    char pad_02C[0x4];
    ArenaMaceGladiatorStates states;    /* 0x030 */
    int effects;                    /* 0x350 */
    char transientData[4];          /* 0x354 */
};

extern "C" {
extern const ArenaPathFollowConfig D_L03_002D53E8[];
extern const ArenaPathFollowConfig D_L03_002D53A8[];
extern const ArenaEnterConfig D_L03_002D5378[];
extern const ArenaGetHitConfig D_L03_003D6E68;
extern const ArenaGetHitConfig D_L03_003D6E80[];
extern const ArenaGetHitConfig D_L03_003D6EA8[];
extern const ArenaGetHitConfig D_L03_003D6ED0;
extern const ArenaPlayAnimConfig D_L03_002D50E0;
extern const ArenaPlayAnimConfig D_L03_002D50F8;
extern const ArenaRushAttackConfig D_L03_002D5270[];
extern const ArenaRushAttackConfig D_L03_002D52E8[];
extern const ArenaMeleeConfig D_L03_002D5110[];
extern const ArenaWindUpMeleeConfig D_L03_002D51B0[];
extern const ArenaWindUpMeleeConfig D_L03_002D5230;
extern const ArenaPlayAnimConfig D_L03_002D50C8;
extern const ArenaMeleeEtiquetteConfig D_L03_003D6DF0[];
extern const MEAttackConfig D_L03_003D6D90[];
extern const MEAttackConfig D_L03_003D6DB0[];
extern const MEAttackConfig D_L03_003D6DD0;
extern const MEAttackConfig D_L03_003D6DE0;
extern const ArenaStunConfig D_L03_002D5428;
extern const ArenaRushAttackParams D_L03_002D52C8;
extern const ArenaRushAttackParams D_L03_002D5340;
extern int D_L03_00294CD4;
extern void ArenaMaceGladiator_PostAnimCallback__FP4Moby(Moby *moby);
extern int G_levelId;
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *data);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int hash, unsigned int level, int replay);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Init__17ArenaStateMachineP4Moby(StateMachine *self, Moby *moby);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(ArenaPathFollow *self, const ArenaPathFollowConfig *config, Navigate *navigate);
extern void Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(ArenaEnter *self, const ArenaEnterConfig *config, Navigate *navigate, State *next, int flag);
extern void Init__11ArenaGetHitPC17ArenaGetHitConfigb(ArenaGetHit *self, const ArenaGetHitConfig *config, int flag);
extern void Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(ArenaPlayAnim *self, const ArenaPlayAnimConfig *config, int flag);
extern void Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(ArenaRushAttack *self, const ArenaRushAttackConfig *config, Navigate *navigate, const ArenaRushAttackParams *params, State *next, int flag);
extern void Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(ArenaMelee *self, const ArenaMeleeConfig *config, State *next, int flag);
extern void Init__16ArenaWindUpMeleePC22ArenaWindUpMeleeConfigP13ArenaBehaviorb(ArenaMelee *self, const ArenaWindUpMeleeConfig *config, State *next, int flag);
extern void Init__19ArenaMeleeEtiquettePC25ArenaMeleeEtiquetteConfigP8Navigateb(ArenaMeleeEtiquette *self, const ArenaMeleeEtiquetteConfig *config, Navigate *navigate, int flag);
extern void AddAttack__19ArenaMeleeEtiquetteP13ArenaBehaviorPC14MEAttackConfig(ArenaMeleeEtiquette *self, State *behavior, const MEAttackConfig *config);
}

/* Construction at a given place. */
inline void *operator new(unsigned int, void *place) throw()
{
    return place;
}

static inline unsigned int GetModelHash(const Moby *moby)
{
    return moby->type->forms[moby->form].modelHash;
}

/* One kind of moby is half again as large as the others. */
static inline unsigned char IsGiant(const Moby *moby)
{
    return GetModelHash(moby) == 0x51798081;
}

static inline void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static inline void SetStunConfig(ArenaStun *self, const ArenaStunConfig *config)
{
    self->config = config;
}

extern "C" int ArenaMaceGladiator_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = (Navigate *)self->params;
    ArenaMaceGladiatorContent *content = (ArenaMaceGladiatorContent *)self->state;
    bool isGiant;
    int variant;
    unsigned int modelHash;

    new (content) ArenaMaceGladiatorContent;

    isGiant = IsGiant(self);
    variant = isGiant ? 1 : 0;
    self->flags |= 0x1030;
    self->unk_7A = 2;
    self->anim->postAnimCallback = ArenaMaceGladiator_PostAnimCallback__FP4Moby;

    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->pos);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 1, &content->navData);
    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1);
    InitTransient(&content->link, self);

    modelHash = self->type->forms[self->form].modelHash;
    content->health = ENEMYSTATS_GetHealth__FUiUib(modelHash, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

    Add__12StateMachineP5State(&content->states.machine, &content->states.enterPrison.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterCafeteria.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterYard.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterShower.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.death.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit2.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit3.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.porked.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.stun.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.playAnim.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.playAnim2.base);
    if (navigate->canJump) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.chargeSlam.base);
        Add__12StateMachineP5State(&content->states.machine, &content->states.jumpSlam.base);
    }
    Add__12StateMachineP5State(&content->states.machine, &content->states.melee.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.slam.base);
    if (isGiant)
        Add__12StateMachineP5State(&content->states.machine, &content->states.superSlam.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.idle.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.etiquette.base);
    if (navigate->followsPath) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.pathFollow.base);
        if (navigate->alternatePath)
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(&content->states.pathFollow, &D_L03_002D53E8[variant], navigate);
        else
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(&content->states.pathFollow, &D_L03_002D53A8[variant], navigate);
    }

    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterPrison, &D_L03_002D5378[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterCafeteria, &D_L03_002D5378[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterYard, &D_L03_002D5378[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterShower, &D_L03_002D5378[variant], navigate, 0, 1);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.death, &D_L03_003D6E68, 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.getHit, &D_L03_003D6E80[variant], 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.getHit2, &D_L03_003D6EA8[variant], 0);
    SetStunConfig(&content->states.porked, 0);
    SetStunConfig(&content->states.stun, &D_L03_002D5428);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.getHit3, &D_L03_003D6ED0, 0);
    SetStunConfig(&content->states.porked, 0);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.playAnim, &D_L03_002D50E0, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.playAnim2, &D_L03_002D50F8, 1);
    Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(&content->states.chargeSlam, &D_L03_002D5270[variant], navigate, &D_L03_002D52C8, 0, 1);
    Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(&content->states.jumpSlam, &D_L03_002D52E8[variant], navigate, &D_L03_002D5340, 0, 1);
    Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(&content->states.melee, &D_L03_002D5110[variant], 0, 1);
    Init__16ArenaWindUpMeleePC22ArenaWindUpMeleeConfigP13ArenaBehaviorb(&content->states.slam, &D_L03_002D51B0[variant], 0, 1);
    Init__16ArenaWindUpMeleePC22ArenaWindUpMeleeConfigP13ArenaBehaviorb(&content->states.superSlam, &D_L03_002D5230, 0, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.idle, &D_L03_002D50C8, 1);

    Init__19ArenaMeleeEtiquettePC25ArenaMeleeEtiquetteConfigP8Navigateb(&content->states.etiquette, &D_L03_003D6DF0[variant], navigate, 1);
    AddAttack__19ArenaMeleeEtiquetteP13ArenaBehaviorPC14MEAttackConfig(&content->states.etiquette, &content->states.melee.base, &D_L03_003D6D90[variant]);
    if (isGiant)
        AddAttack__19ArenaMeleeEtiquetteP13ArenaBehaviorPC14MEAttackConfig(&content->states.etiquette, &content->states.superSlam.base, &D_L03_003D6DB0[variant]);
    else
        AddAttack__19ArenaMeleeEtiquetteP13ArenaBehaviorPC14MEAttackConfig(&content->states.etiquette, &content->states.slam.base, &D_L03_003D6DB0[variant]);
    if (navigate->canJump) {
        AddAttack__19ArenaMeleeEtiquetteP13ArenaBehaviorPC14MEAttackConfig(&content->states.etiquette, &content->states.chargeSlam.base, &D_L03_003D6DD0);
        AddAttack__19ArenaMeleeEtiquetteP13ArenaBehaviorPC14MEAttackConfig(&content->states.etiquette, &content->states.jumpSlam.base, &D_L03_003D6DE0);
    }

    Init__17ArenaStateMachineP4Moby(&content->states.machine, self);
    Setup__12StateMachinePvi(&content->states.machine, content->transientData, D_L03_00294CD4);
    content->effects = 0;
    return 1;
}
