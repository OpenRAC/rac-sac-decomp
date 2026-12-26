/* ArenaSpiderBot_Init__FP4Moby -- 2084 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a spider bot: builds its content, navigation and health, registers every state
 * of its state machine and hands each one the configuration of its variant. The retail code
 * empties the list of the effects twice, in the constructor of the content and near the end.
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

typedef struct SpiderBot_FireMissile {
    ArenaFireProjectile fire;       /* 0x00 */
    int unk_20;                     /* 0x20 */
} SpiderBot_FireMissile;

typedef struct ANIM_Manipulator {
    char data[0x14];
} ANIM_Manipulator;

typedef struct ArenaEffect {
    ArenaEffect()
    {
        unk_00 = 0;
        scale = 1.0f;
        unk_08 = 0;
        unk_04 = 0;
    }

    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    int unk_08;                     /* 0x08 */
    float scale;                    /* 0x0C */
} ArenaEffect;

typedef struct SpiderBot_FireLaserShotConfig {
    char data[4];
} SpiderBot_FireLaserShotConfig;

typedef struct Navigate {
    char pad_000[0x34];
    float shot_34;                  /* 0x034 */
    float shot_38;                  /* 0x038 */
    float shot_3C;                  /* 0x03C */
    float shot_40;                  /* 0x040 */
    unsigned char shotCount;        /* 0x044 */
    char pad_045[0x3];
    float shotAngle;                /* 0x048 */
    float shotAttack_4C;            /* 0x04C */
    float shotAttack_50;            /* 0x050 */
    unsigned char shotFlag;         /* 0x054 */
    unsigned char canFireMissile;   /* 0x055 */
    unsigned char missileFlag;      /* 0x056 */
    unsigned char missileFlag2;     /* 0x057 */
    float missile_58;               /* 0x058 */
    float missile_5C;               /* 0x05C */
    float missile_60;               /* 0x060 */
    float missile_64;               /* 0x064 */
    float missile_68;               /* 0x068 */
    float missileAngle;             /* 0x06C */
    float missileAttack_70;         /* 0x070 */
    float missileAttack_74;         /* 0x074 */
    unsigned char canRush;          /* 0x078 */
    unsigned char rushFlag;         /* 0x079 */
    char pad_07A[0x2];
    float rush_7C;                  /* 0x07C */
    float rush_80;                  /* 0x080 */
    float rush_84;                  /* 0x084 */
    float rush_88;                  /* 0x088 */
    float rush_8C;                  /* 0x08C */
    float rush_90;                  /* 0x090 */
    unsigned char canFireLaser;     /* 0x094 */
    unsigned char laserFlag;        /* 0x095 */
    unsigned char laserFlag2;       /* 0x096 */
    char pad_097[0x1];
    float laser_98;                 /* 0x098 */
    float laser_9C;                 /* 0x09C */
    float laser_A0;                 /* 0x0A0 */
    float laser_A4;                 /* 0x0A4 */
    float laser_A8;                 /* 0x0A8 */
    float laserAngle;               /* 0x0AC */
    float laserAttack_B0;           /* 0x0B0 */
    float laserAttack_B4;           /* 0x0B4 */
    unsigned char followsPath;      /* 0x0B8 */
    unsigned char alternatePath;    /* 0x0B9 */
} Navigate;

class MobyStateMachine;
class ArenaStateMachine;
struct ArenaSpiderBotStates;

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

extern "C" ArenaSpiderBotStates *func_L03_0D4BA8(ArenaSpiderBotStates *self);

/* The state machine and every behaviour it can be in. */
struct ArenaSpiderBotStates {
    ArenaSpiderBotStates() { func_L03_0D4BA8(this); }

    StateMachine machine;           /* 0x128 */
    ArenaPlayAnim idle;             /* 0x1B4 */
    ArenaPlayAnim taunt;            /* 0x1C8 */
    ArenaPlayAnim taunt2;           /* 0x1DC */
    ArenaMelee melee;               /* 0x1F0 */
    ArenaPursue pursue;             /* 0x20C */
    ArenaRetreat retreat;           /* 0x224 */
    ArenaFireProjectile fireShot;   /* 0x23C */
    SpiderBot_FireMissile fireMissile;/* 0x25C */
    SpiderBot_FireMissile fireLaser;/* 0x280 */
    ArenaRushAttack rush;           /* 0x2A4 */
    ArenaMoveAndFight moveAndFight; /* 0x2C8 */
    ArenaGetHit death;              /* 0x34C */
    ArenaStun porked;               /* 0x364 */
    ArenaGetHit getHit;             /* 0x378 */
    ArenaGetHit getHit2;            /* 0x390 */
    ArenaPathFollow pathFollow;     /* 0x3A8 */
    ArenaEnter enterPrison;         /* 0x3CC */
    ArenaEnter enterCafeteria;      /* 0x3F8 */
    ArenaEnter enterYard;           /* 0x424 */
    ArenaStun stun;                 /* 0x450 */
};

class ArenaSpiderBotContent : public ArenaEnemyContent {
public:
    ArenaSpiderBotContent() { effects = 0; }
    virtual unsigned int KickoffMoby(Moby *moby, Moby *source, Moby *target, void *data);
    virtual ArenaStateMachine *GetArenaStateMachine();

    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x24];
    NavMeshUserData navData;        /* 0x044 */
    int unk_48;                     /* 0x048 */
    char pad_04C[0x34];
    unsigned char unk_80;           /* 0x080 */
    char pad_081[0x3];
    ArenaFireProjectileParams shotParams;/* 0x084 */
    ArenaFireProjectileParams missileParams;/* 0x0A0 */
    ArenaFireProjectileParams laserParams;/* 0x0BC */
    ArenaRushAttackParams rushParams;/* 0x0D8 */
    ANIM_Manipulator manipulator;   /* 0x0F4 */
    ArenaEffect effect;             /* 0x108 */
    char pad_118[0x10];
    ArenaSpiderBotStates states;      /* 0x128 */
    char pad_464[0x4];
    int effects;                    /* 0x468 */
    char transientData[4];          /* 0x46C */
};

extern "C" const ArenaPathFollowConfig D_L03_002D5E80[];
extern "C" const ArenaPathFollowConfig D_L03_002D5E40[];
extern "C" const ArenaEnterConfig D_L03_002D5EC0[];
extern "C" const ArenaPlayAnimConfig D_L03_002D5DB0;
extern "C" const ArenaPlayAnimConfig D_L03_003D7F88[];
extern "C" const ArenaPlayAnimConfig D_L03_003D7FB8[];
extern "C" const ArenaMeleeConfig D_L03_002D5DC8[];
extern "C" const ArenaPursueConfig D_L03_003D7FE8[];
extern "C" const ArenaRetreatConfig D_L03_003D8018[];
extern "C" const ArenaGetHitConfig D_L03_003D7F30;
extern "C" const ArenaGetHitConfig D_L03_003D7EE0[];
extern "C" const ArenaGetHitConfig D_L03_003D7F08[];
extern "C" const ArenaMoveAndFightConfig D_L03_003D7F48[];
extern "C" const ArenaFireProjectileConfig D_L03_002D5C68[];
extern "C" const ArenaRushAttackConfig D_L03_002D5D58[];
extern "C" const ArenaStunConfig D_L03_002D5F10;
extern "C" const ArenaFireProjectileConfig D_L03_002D5CD8[];
extern "C" const SpiderBot_FireLaserShotConfig D_L03_002D5D48;
extern "C" int D_L03_00295114;
extern "C" float cosf(float x);
extern "C" void ArenaSpiderBot_PostAnimCallback__FP4Moby(Moby *moby);
extern "C" void Init__23SpiderBot_FireLaserShotPC29SpiderBot_FireLaserShotConfigPC25ArenaFireProjectileParamsb(SpiderBot_FireMissile *self, const SpiderBot_FireLaserShotConfig *config, const ArenaFireProjectileParams *params, int flag);
extern "C" void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *self, unsigned int bone, unsigned int flags);
extern "C" void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(MobyAnim *mixer, ANIM_Manipulator *manipulator);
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
extern "C" void Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(ArenaRushAttack *self, const ArenaRushAttackConfig *config, Navigate *navigate, const ArenaRushAttackParams *params, State *next, int flag);

static __inline__ void InitMissile(SpiderBot_FireMissile *self, const ArenaFireProjectileConfig *config, const ArenaFireProjectileParams *params, int flag)
{
    Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(&self->fire, config, params, flag);
    self->unk_20 = 0;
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

extern "C" int ArenaSpiderBot_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = (Navigate *)self->params;
    ArenaSpiderBotContent *content = (ArenaSpiderBotContent *)self->state;
    int isBig;
    int variant;
    unsigned int modelHash;

    new (content) ArenaSpiderBotContent;

    isBig = self->type->forms[self->form].modelHash == 0x678A6238;
    variant = 0;
    if (isBig) {
        variant = 1;
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, 1, 1);
    } else {
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, 1, 0);
    }
    self->flags |= 0x1030;
    self->anim->postAnimCallback = ArenaSpiderBot_PostAnimCallback__FP4Moby;
    content->unk_48 = 0;
    content->unk_80 = 0;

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
    if (navigate->canFireMissile)
        Add__12StateMachineP5State(&content->states.machine, &content->states.fireMissile.fire.base);
    if (navigate->canRush)
        Add__12StateMachineP5State(&content->states.machine, &content->states.rush.base);
    if (navigate->canFireLaser)
        Add__12StateMachineP5State(&content->states.machine, &content->states.fireLaser.fire.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.idle.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.moveAndFight.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.taunt2.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.taunt.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.pursue.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.melee.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.retreat.base);
    if (navigate->followsPath) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.pathFollow.base);
        if (navigate->alternatePath)
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(&content->states.pathFollow, &D_L03_002D5E80[variant], navigate);
        else
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(&content->states.pathFollow, &D_L03_002D5E40[variant], navigate);
    }

    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterPrison, &D_L03_002D5EC0[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterCafeteria, &D_L03_002D5EC0[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enterYard, &D_L03_002D5EC0[variant], navigate, 0, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.idle, &D_L03_002D5DB0, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.taunt, &D_L03_003D7F88[variant], 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.taunt2, &D_L03_003D7FB8[variant], 1);
    Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(&content->states.melee, &D_L03_002D5DC8[variant], &content->states.retreat.base, 1);
    Init__11ArenaPursuePC17ArenaPursueConfigP8Navigateb(&content->states.pursue, &D_L03_003D7FE8[variant], navigate, 1);
    Init__12ArenaRetreatPC18ArenaRetreatConfigP8Navigateb(&content->states.retreat, &D_L03_003D8018[variant], navigate, 1);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.death, &D_L03_003D7F30, 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.getHit, &D_L03_003D7EE0[variant], 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.getHit2, &D_L03_003D7F08[variant], 0);
    SetStunConfig(&content->states.porked, 0);
    SetStunConfig(&content->states.stun, &D_L03_002D5F10);
    Init__17ArenaMoveAndFightPC23ArenaMoveAndFightConfigP8Navigateb(&content->states.moveAndFight, &D_L03_003D7F48[variant], navigate, 1);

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
    Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(&content->states.fireShot, &D_L03_002D5C68[variant], &content->shotParams, 1);
    AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(&content->states.moveAndFight, &content->states.fireShot.base, navigate->shotAttack_4C, navigate->shotAttack_50, 0);

    if (navigate->canFireMissile) {
        content->missileParams.unk_00 = navigate->missile_68;
        content->missileParams.unk_04 = navigate->missile_58;
        content->missileParams.unk_08 = navigate->missile_5C;
        content->missileParams.unk_0C = navigate->missile_60;
        content->missileParams.unk_10 = navigate->missile_64;
        content->missileParams.count = 1;
        content->missileParams.unk_15 = navigate->missileFlag != 0;
        content->missileParams.unk_16 = navigate->missileFlag2 != 0;
        content->missileParams.unk_17 = 0;
        content->missileParams.minCos = cosf(navigate->missileAngle * 3.14159274f / 180.0f);
        InitMissile(&content->states.fireMissile, &D_L03_002D5CD8[variant], &content->missileParams, 1);
        AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(&content->states.moveAndFight, &content->states.fireMissile.fire.base, navigate->missileAttack_70, navigate->missileAttack_74, 0);
    }
    if (navigate->canFireLaser) {
        content->laserParams.unk_00 = navigate->laser_A8;
        content->laserParams.unk_04 = navigate->laser_98;
        content->laserParams.unk_08 = navigate->laser_9C;
        content->laserParams.unk_0C = navigate->laser_A0;
        content->laserParams.unk_10 = navigate->laser_A4;
        content->laserParams.count = 1;
        content->laserParams.unk_15 = navigate->laserFlag != 0;
        content->laserParams.unk_16 = navigate->laserFlag2 != 0;
        content->laserParams.unk_17 = 0;
        content->laserParams.minCos = cosf(navigate->laserAngle * 3.14159274f / 180.0f);
        Init__23SpiderBot_FireLaserShotPC29SpiderBot_FireLaserShotConfigPC25ArenaFireProjectileParamsb(&content->states.fireLaser, &D_L03_002D5D48, &content->laserParams, 1);
        AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(&content->states.moveAndFight, &content->states.fireLaser.fire.base, navigate->laserAttack_B0, navigate->laserAttack_B4, 0);
    }
    if (navigate->canRush) {
        content->rushParams.unk_00 = navigate->rush_7C;
        content->rushParams.unk_04 = navigate->rush_80;
        content->rushParams.unk_08 = 0.0f;
        content->rushParams.unk_0C = navigate->rush_84;
        content->rushParams.unk_10 = navigate->rush_88;
        content->rushParams.unk_18 = navigate->rushFlag != 0;
        content->rushParams.unk_19 = 1;
        content->rushParams.unk_1A = 0;
        content->rushParams.unk_1B = 0;
        Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(&content->states.rush, &D_L03_002D5D58[variant], navigate, &content->rushParams, &content->states.retreat.base, 1);
        AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(&content->states.moveAndFight, &content->states.rush.base, navigate->rush_8C, navigate->rush_90, 0);
    }

    Init__17ArenaStateMachineP4Moby(&content->states.machine, self);
    Setup__12StateMachinePvi(&content->states.machine, content->transientData, D_L03_00295114);
    content->effects = 0;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&content->manipulator, 0x17, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->anim, &content->manipulator);
    return 1;
}
