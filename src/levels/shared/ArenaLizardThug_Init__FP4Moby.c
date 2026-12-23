/* ArenaLizardThug_Init__FP4Moby -- 2212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a lizard thug: builds its content, navigation and health, registers every
 * state of its state machine and hands each one the configuration of its variant.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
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

typedef union MobyFlags {
    unsigned int all;
    struct {
        unsigned int unk_00 : 17;
        unsigned int unk_17 : 1;
        unsigned int unk_18 : 14;
    } bits;
} MobyFlags;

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
    MobyFlags flags;                /* 0x64 */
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

typedef struct Navigate {
    char pad_00[0x34];
    float shot_34;                  /* 0x34 */
    float shot_38;                  /* 0x38 */
    float shot_3C;                  /* 0x3C */
    float shot_40;                  /* 0x40 */
    float shotCount;                /* 0x44 */
    float shotAngle;                /* 0x48, degrees */
    float shotAttack_4C;            /* 0x4C */
    float shotAttack_50;            /* 0x50 */
    unsigned char shotFlag;         /* 0x54 */
    unsigned char canThrow;         /* 0x55 */
    unsigned char unk_56;           /* 0x56 */
    unsigned char throwFlag;        /* 0x57 */
    unsigned char followsPath;      /* 0x58 */
    unsigned char alternatePath;    /* 0x59 */
    char pad_5A[2];
    float throw_5C;                 /* 0x5C */
    float throw_60;                 /* 0x60 */
    float throw_64;                 /* 0x64 */
    float throw_68;                 /* 0x68 */
    float throwAngle;               /* 0x6C, degrees */
    float throwAttack_70;           /* 0x70 */
    float throwAttack_74;           /* 0x74 */
} Navigate;

typedef struct NavMeshUserData {
    char pad_00[4];
} NavMeshUserData;

typedef struct StateMachine {
    char pad_00[0x8C];
} StateMachine;

/* One behaviour of the thug; every kind of state derives from it. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct ArenaPlayAnim {
    State base;                     /* 0x00 */
    char pad_0C[8];
} ArenaPlayAnim;

typedef struct LizardThug_Taunt {
    ArenaPlayAnim anim;             /* 0x00 */
    char pad_14[4];
} LizardThug_Taunt;

typedef struct ArenaMelee {
    State base;                     /* 0x00 */
    char pad_0C[0x10];
} ArenaMelee;

typedef struct ArenaRushAttack {
    State base;                     /* 0x00 */
    char pad_0C[0x18];
} ArenaRushAttack;

typedef struct ArenaPursue {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} ArenaPursue;

typedef struct ArenaRetreat {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} ArenaRetreat;

typedef struct ArenaFireProjectile {
    State base;                     /* 0x00 */
    char pad_0C[0x14];
} ArenaFireProjectile;

typedef struct LizardThug_ThrowCocktail {
    ArenaFireProjectile fire;       /* 0x00 */
    char pad_20[8];
} LizardThug_ThrowCocktail;

typedef struct ArenaMoveAndFight {
    State base;                     /* 0x00 */
    char pad_0C[0x78];
} ArenaMoveAndFight;

typedef struct ArenaGetHit {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} ArenaGetHit;

typedef struct ArenaStunConfig {
    int unk_00;                     /* 0x00 */
} ArenaStunConfig;

typedef struct ArenaStun {
    State base;                     /* 0x00 */
    int unk_0C;                     /* 0x0C */
    const ArenaStunConfig *config;  /* 0x10 */
} ArenaStun;

typedef struct ArenaPathFollow {
    State base;                     /* 0x00 */
    char pad_0C[0x18];
} ArenaPathFollow;

typedef struct ArenaEnter {
    State base;                     /* 0x00 */
    char pad_0C[0x20];
} ArenaEnter;

typedef struct LizardThugStates {
    StateMachine machine;           /* 0x000 */
    ArenaPlayAnim playAnim;         /* 0x08C */
    ArenaPlayAnim pumpFist;         /* 0x0A0 */
    LizardThug_Taunt taunt;         /* 0x0B4 */
    ArenaMelee shivvin;             /* 0x0CC */
    ArenaRushAttack rush;           /* 0x0E8 */
    ArenaPursue pursue;             /* 0x10C */
    ArenaRetreat retreat;           /* 0x124 */
    ArenaFireProjectile fireShot;   /* 0x13C */
    LizardThug_ThrowCocktail throwCocktail; /* 0x15C */
    ArenaMoveAndFight moveAndFight; /* 0x184 */
    ArenaGetHit death;              /* 0x208 */
    ArenaStun porked;               /* 0x220 */
    ArenaGetHit getHit;             /* 0x234 */
    ArenaGetHit getHit2;            /* 0x24C */
    ArenaPathFollow pathFollow;     /* 0x264 */
    ArenaEnter enterPrison;         /* 0x288 */
    ArenaEnter enterCafeteria;      /* 0x2B4 */
    ArenaEnter enterYard;           /* 0x2E0 */
    ArenaEnter enterShower;         /* 0x30C */
    ArenaStun stun;                 /* 0x338 */
    ArenaFireProjectile throwBeacon;    /* 0x34C */
    ArenaFireProjectile superShot;  /* 0x36C */
} LizardThugStates;

typedef struct ArenaFireProjectileParams {
    int unk_00;                     /* 0x00 */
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

typedef struct ArenaLizardThugContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x24];
    NavMeshUserData navData;        /* 0x044 */
    ArenaFireProjectileParams shotParams;       /* 0x048 */
    ArenaFireProjectileParams superShotParams;  /* 0x064 */
    ArenaFireProjectileParams throwParams;      /* 0x080 */
    float accuracy;                 /* 0x09C */
    unsigned char inGrid;           /* 0x0A0 */
    char pad_0A1[3];
    int unk_0A4;                    /* 0x0A4 */
    LizardThugStates states;        /* 0x0A8 */
    int effects;                    /* 0x434 */
    char transientData[4];          /* 0x438 */
} ArenaLizardThugContent;

typedef struct ArenaPathFollowConfig { char data[0x20]; } ArenaPathFollowConfig;
typedef struct ArenaEnterConfig { char data[0x18]; } ArenaEnterConfig;
typedef struct ArenaGetHitConfig { char data[0x14]; } ArenaGetHitConfig;
typedef struct ArenaPlayAnimConfig { char data[0x18]; } ArenaPlayAnimConfig;
typedef struct ArenaRushAttackConfig { char data[0x2C]; } ArenaRushAttackConfig;
typedef struct ArenaRushAttackParams { char data[0x1C]; } ArenaRushAttackParams;
typedef struct ArenaMeleeConfig { char data[0x3C]; } ArenaMeleeConfig;
typedef struct ArenaPursueConfig { char data[0x18]; } ArenaPursueConfig;
typedef struct ArenaRetreatConfig { char data[0x14]; } ArenaRetreatConfig;
typedef struct ArenaMoveAndFightConfig { char data[0x20]; } ArenaMoveAndFightConfig;
typedef struct ArenaFireProjectileConfig { char data[0x38]; } ArenaFireProjectileConfig;

/* Configurations; the arrays hold one entry for each of the two models. */
extern const char _vt$22ArenaLizardThugContent[];
extern const ArenaEnterConfig D_L03_002D4CC8[];
extern const ArenaPlayAnimConfig D_L03_002D4B60;
extern const ArenaPlayAnimConfig D_L03_003D6578[];
extern const ArenaPlayAnimConfig D_L03_003D6548[];
extern const ArenaMeleeConfig D_L03_002D4B78[];
extern const ArenaRushAttackConfig D_L03_002D4BF0[];
extern const ArenaRushAttackParams D_L03_002D4CF8;
extern const ArenaPursueConfig D_L03_003D65A8[];
extern const ArenaRetreatConfig D_L03_003D65D8[];
extern const ArenaGetHitConfig D_L03_003D64F0;
extern const ArenaGetHitConfig D_L03_003D64A0[];
extern const ArenaGetHitConfig D_L03_003D64C8[];
extern const ArenaStunConfig D_L03_002D4D18;
extern const ArenaMoveAndFightConfig D_L03_003D6508[];
extern const ArenaFireProjectileConfig D_L03_002D4A48[];
extern const ArenaFireProjectileConfig D_L03_002D4AF0[];
extern const ArenaFireProjectileConfig D_L03_002D4AB8;
extern const ArenaPathFollowConfig D_L03_002D4C88[];
extern const ArenaPathFollowConfig D_L03_002D4C48[];
extern unsigned char LizardThugMeshGroup_Molotov;
extern int D_L03_00294B70;
extern int G_levelId;

extern float cosf(float x);
extern LizardThugStates *func_L03_0C5D58(LizardThugStates *self);
extern void ArenaLizardThug_PostAnimCallback__FP4Moby(Moby *moby);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate,
                                                                      Moby *moby, int type,
                                                                      void *data);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int hash, unsigned int level, int replay);
extern void ResetTimer__16LizardThug_Taunt(LizardThug_Taunt *self);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(
    ArenaPathFollow *self, const ArenaPathFollowConfig *config, Navigate *navigate);
extern void Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(
    ArenaEnter *self, const ArenaEnterConfig *config, Navigate *navigate, State *next, int flag);
extern void Init__11ArenaGetHitPC17ArenaGetHitConfigb(ArenaGetHit *self,
                                                      const ArenaGetHitConfig *config, int flag);
extern void Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(ArenaPlayAnim *self,
                                                          const ArenaPlayAnimConfig *config,
                                                          int flag);
extern void Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(
    ArenaRushAttack *self, const ArenaRushAttackConfig *config, Navigate *navigate,
    const ArenaRushAttackParams *params, State *next, int flag);
extern void Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(ArenaMelee *self,
                                                                    const ArenaMeleeConfig *config,
                                                                    State *next, int flag);
extern void Init__11ArenaPursuePC17ArenaPursueConfigP8Navigateb(ArenaPursue *self,
                                                                const ArenaPursueConfig *config,
                                                                Navigate *navigate, int flag);
extern void Init__12ArenaRetreatPC18ArenaRetreatConfigP8Navigateb(ArenaRetreat *self,
                                                                  const ArenaRetreatConfig *config,
                                                                  Navigate *navigate, int flag);
extern void Init__17ArenaMoveAndFightPC23ArenaMoveAndFightConfigP8Navigateb(
    ArenaMoveAndFight *self, const ArenaMoveAndFightConfig *config, Navigate *navigate, int flag);
extern void Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(
    ArenaFireProjectile *self, const ArenaFireProjectileConfig *config,
    const ArenaFireProjectileParams *params, int flag);
extern void AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(ArenaMoveAndFight *self,
                                                              State *behavior, float first,
                                                              float second, int enabled);
extern void Init__17ArenaStateMachineP4Moby(StateMachine *self, Moby *moby);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);

/* Constructs the content in the memory the moby already owns. */
static __inline__ void ConstructContent(ArenaLizardThugContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$22ArenaLizardThugContent;
        func_L03_0C5D58(&self->states);
        self->effects = 0;
    }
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

static __inline__ void InitTaunt(LizardThug_Taunt *self, const ArenaPlayAnimConfig *config, int flag)
{
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&self->anim, config, flag);
    ResetTimer__16LizardThug_Taunt(self);
}

/* Tells whether a gadget is missing from the boolean that tells whether it is owned. */
static __inline__ unsigned char IsMissing(unsigned char owned)
{
    return owned ^ 1;
}

int ArenaLizardThug_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = self->params;
    ArenaLizardThugContent *content = self->state;
    int isElite;
    int variant;
    unsigned int modelHash;

    ConstructContent(content);

    isElite = self->type->forms[self->form].modelHash == 0xE49420F;
    self->flags.all |= 0x1030;
    self->flags.bits.unk_17 = IsMissing(GADGET_PlayerHasGadget__FUi(0x1B));
    if (isElite)
        variant = 1;
    else
        variant = 0;
    self->unk_7A = 2;
    self->anim->postAnimCallback = ArenaLizardThug_PostAnimCallback__FP4Moby;
    content->accuracy = 0.0f;
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, LizardThugMeshGroup_Molotov, 0);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, 4, isElite);

    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->pos);
    if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 1,
                                                                    &content->navData))
        return 0;

    modelHash = self->type->forms[self->form].modelHash;
    content->health = ENEMYSTATS_GetHealth__FUiUib(modelHash, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());

    Add__12StateMachineP5State(&content->states.machine, &content->states.enterPrison.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterCafeteria.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterYard.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enterShower.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.death.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit2.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.porked.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.stun.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.fireShot.base);
    if (navigate->canThrow)
        Add__12StateMachineP5State(&content->states.machine, &content->states.throwCocktail.fire.base);
    if (isElite) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.throwBeacon.base);
        Add__12StateMachineP5State(&content->states.machine, &content->states.superShot.base);
    }
    Add__12StateMachineP5State(&content->states.machine, &content->states.playAnim.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.moveAndFight.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.taunt.anim.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.pumpFist.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.pursue.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.rush.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.shivvin.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.retreat.base);

    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(
        &content->states.enterPrison, &D_L03_002D4CC8[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(
        &content->states.enterCafeteria, &D_L03_002D4CC8[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(
        &content->states.enterYard, &D_L03_002D4CC8[variant], navigate, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(
        &content->states.enterShower, &D_L03_002D4CC8[variant], navigate, 0, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.playAnim, &D_L03_002D4B60, 1);
    InitTaunt(&content->states.taunt, &D_L03_003D6578[variant], 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.pumpFist,
                                                  &D_L03_003D6548[variant], 1);
    Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(
        &content->states.shivvin, &D_L03_002D4B78[variant], &content->states.retreat.base, 1);
    Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(
        &content->states.rush, &D_L03_002D4BF0[variant], navigate, &D_L03_002D4CF8,
        &content->states.shivvin.base, 1);
    Init__11ArenaPursuePC17ArenaPursueConfigP8Navigateb(
        &content->states.pursue, &D_L03_003D65A8[variant], navigate, 1);
    Init__12ArenaRetreatPC18ArenaRetreatConfigP8Navigateb(
        &content->states.retreat, &D_L03_003D65D8[variant], navigate, 1);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.death, &D_L03_003D64F0, 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.getHit, &D_L03_003D64A0[variant], 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.getHit2, &D_L03_003D64C8[variant], 0);
    SetStunConfig(&content->states.stun, &D_L03_002D4D18);
    SetStunConfig(&content->states.porked, 0);
    Init__17ArenaMoveAndFightPC23ArenaMoveAndFightConfigP8Navigateb(
        &content->states.moveAndFight, &D_L03_003D6508[variant], navigate, 1);

    content->shotParams.unk_00 = 0;
    content->shotParams.unk_04 = navigate->shot_34;
    content->shotParams.unk_08 = navigate->shot_38;
    content->shotParams.unk_0C = navigate->shot_3C;
    content->shotParams.unk_10 = navigate->shot_40;
    content->shotParams.count = (int)navigate->shotCount;
    content->shotParams.unk_15 = navigate->shotFlag != 0;
    content->shotParams.unk_16 = 0;
    content->shotParams.unk_17 = 0;
    content->shotParams.minCos = cosf(navigate->shotAngle * 3.14159274f / 180.0f);
    Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(
        &content->states.fireShot, &D_L03_002D4A48[variant], &content->shotParams, 1);
    AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(
        &content->states.moveAndFight, &content->states.fireShot.base, navigate->shotAttack_4C,
        navigate->shotAttack_50, 0);

    if (navigate->canThrow) {
        content->throwParams.unk_00 = 0;
        content->throwParams.unk_04 = navigate->throw_5C;
        content->throwParams.unk_08 = navigate->throw_60;
        content->throwParams.unk_0C = navigate->throw_64;
        content->throwParams.unk_10 = navigate->throw_68;
        content->throwParams.count = 1;
        content->throwParams.unk_15 = navigate->throwFlag != 0;
        content->throwParams.unk_16 = 0;
        content->throwParams.unk_17 = 0;
        content->throwParams.minCos = cosf(navigate->throwAngle * 3.14159274f / 180.0f);
        Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(
            &content->states.throwCocktail.fire, &D_L03_002D4AF0[variant], &content->throwParams, 1);
        AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(
            &content->states.moveAndFight, &content->states.throwCocktail.fire.base,
            navigate->throwAttack_70, navigate->throwAttack_74, 0);
    }

    if (isElite) {
        content->throwParams.unk_00 = 0;
        content->throwParams.unk_04 = navigate->throw_5C;
        content->throwParams.unk_08 = navigate->throw_60;
        content->throwParams.unk_0C = navigate->throw_64;
        content->throwParams.unk_10 = navigate->throw_68;
        content->throwParams.count = 1;
        content->throwParams.unk_15 = navigate->throwFlag != 0;
        content->throwParams.unk_16 = 0;
        content->throwParams.unk_17 = 0;
        content->throwParams.minCos = cosf(navigate->throwAngle * 3.14159274f / 180.0f);
        Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(
            &content->states.throwBeacon, &D_L03_002D4AF0[variant], &content->throwParams, 1);
        AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(
            &content->states.moveAndFight, &content->states.throwBeacon.base,
            navigate->throwAttack_70, navigate->throwAttack_74, 0);

        content->superShotParams.unk_00 = 0;
        content->superShotParams.unk_04 = navigate->shot_34;
        content->superShotParams.unk_08 = navigate->shot_38;
        content->superShotParams.unk_0C = navigate->shot_3C;
        content->superShotParams.unk_10 = navigate->shot_40;
        content->superShotParams.count = 1;
        content->superShotParams.unk_15 = navigate->shotFlag != 0;
        content->superShotParams.unk_16 = 0;
        content->superShotParams.unk_17 = 0;
        content->superShotParams.minCos = cosf(navigate->shotAngle * 3.14159274f / 180.0f);
        Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(
            &content->states.superShot, &D_L03_002D4AB8, &content->superShotParams, 1);
        AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(
            &content->states.moveAndFight, &content->states.superShot.base,
            navigate->throwAttack_70, navigate->throwAttack_74, 0);
    }

    if (navigate->followsPath) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.pathFollow.base);
        if (navigate->alternatePath)
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(
                &content->states.pathFollow, &D_L03_002D4C88[variant], navigate);
        else
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(
                &content->states.pathFollow, &D_L03_002D4C48[variant], navigate);
    }

    Init__17ArenaStateMachineP4Moby(&content->states.machine, self);
    Setup__12StateMachinePvi(&content->states.machine, content->transientData, D_L03_00294B70);
    content->effects = 0;
    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1);
    InitTransient(&content->link, self);
    content->unk_0A4 = 0;
    return 1;
}
