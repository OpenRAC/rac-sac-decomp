/* StaticMidge_Init__FP4Moby -- 1796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a static midge up: constructs its content, prepares navigation, health and
 * alert data, initializes every behaviour, adds them to the state machine and
 * enters the midge in its enemy wave or spawns it at once.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float z;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

struct Moby;

typedef struct MobySub {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);        /* 0xB0 */
} MobySub;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[8];
    MobySub *sub;                   /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x1C];
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char enemyCount;       /* 0x68 */
} EnemyWaveState;

typedef struct Navigate {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
} Navigate;

typedef struct NavMeshUserData {
    unsigned char unk_00[3];        /* 0x00 */
} NavMeshUserData;

typedef struct Trigger Trigger;
typedef struct Curve Curve;

typedef struct TargetParams {
    char pad_00[0x10];
    float unk_10;                   /* 0x10 */
} TargetParams;

typedef struct StaticMidgeParams {
    Navigate navigate;              /* 0x00 */
    char pad_08[0x2C];
    Moby *unk_34;                   /* 0x34 */
    Moby *unk_38;                   /* 0x38 */
    Curve *patrolCurve;             /* 0x3C */
    char pad_40[2];
    unsigned char usesNavMesh;      /* 0x42 */
    unsigned char unk_43;           /* 0x43 */
    char pad_44[8];
    unsigned char wanders;          /* 0x4C */
    unsigned char hasClank;         /* 0x4D */
    char pad_4E[2];
    Trigger *wanderTrigger;         /* 0x50 */
    char pad_54[0x14];
    MobyLink wave;                  /* 0x68 */
    Curve *introPath;               /* 0x6C */
    char pad_70[4];
    Moby *defendTarget;             /* 0x74 */
} StaticMidgeParams;

/* One behaviour of an enemy; every kind of state has its own vtable. */
typedef struct State {
    struct State *next;             /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *head;                    /* 0x00 */
    char pad_04[0xC];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct AlertData {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    VEC2 position;                  /* 0x08 */
    int unk_10;                     /* 0x10 */
} AlertData;

typedef struct AlertBehaviorData {
    AlertData *alert;               /* 0x00 */
    const void *config;             /* 0x04 */
    Moby *unk_08;                   /* 0x08 */
    char pad_0C[0x10];
} AlertBehaviorData;

typedef struct ChaseAction {
    int unk_00;                     /* 0x00 */
} ChaseAction;

typedef struct PlayAnimState {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
} PlayAnimState;

typedef struct MidgeStomp {
    State base;                     /* 0x00 */
    Navigate *navigate;             /* 0x0C */
    const void *config;             /* 0x10 */
    int unk_14;                     /* 0x14 */
    int unk_18;                     /* 0x18 */
    int unk_1C;                     /* 0x1C */
    int unk_20;                     /* 0x20 */
    AlertBehaviorData *behavior;    /* 0x24 */
    unsigned int flags;             /* 0x28 */
    int unk_2C;                     /* 0x2C */
    int unk_30;                     /* 0x30 */
    const void *stompConfig;        /* 0x34 */
    unsigned char unk_38;           /* 0x38 */
    char pad_39[7];
} MidgeStomp;

typedef struct MidgeAlertChase {
    State base;                     /* 0x00 */
    Navigate *navigate;             /* 0x0C */
    const void *config;             /* 0x10 */
    ChaseAction *action;            /* 0x14 */
    AlertBehaviorData *behavior;    /* 0x18 */
} MidgeAlertChase;

typedef struct GetHit {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    State *next;                    /* 0x10 */
} GetHit;

typedef struct MidgeTakeDown {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    unsigned char *waveIndex;       /* 0x10 */
    Moby *unk_14;                   /* 0x14 */
    Moby *unk_18;                   /* 0x18 */
    AlertData *alert;               /* 0x1C */
    Navigate *navigate;             /* 0x20 */
} MidgeTakeDown;

typedef struct Hypnotized {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    AlertData *alert;               /* 0x10 */
    int unk_14;                     /* 0x14 */
} Hypnotized;

typedef struct MidgeIntroPath {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    Navigate *navigate;             /* 0x10 */
    unsigned char unk_14;           /* 0x14 */
    unsigned char unk_15;           /* 0x15 */
    char pad_16[2];
} MidgeIntroPath;

typedef struct MidgeCelebrate {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    int timer;                      /* 0x10 */
} MidgeCelebrate;

typedef struct MidgeHack {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
    float unk_18;                   /* 0x18 */
} MidgeHack;

typedef struct StaticMidgeContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    char pad_08[0x18];
    AlertData alert;                /* 0x020 */
    AlertBehaviorData behavior;     /* 0x034 */
    NavMeshUserData navMeshData;    /* 0x050 */
    unsigned char waveIndex;        /* 0x053 */
    unsigned char unk_54;           /* 0x054 */
    char pad_55[3];
    StateMachine machine;           /* 0x058 */
    State midgeStatic;              /* 0x06C */
    char pad_78[0x30];
    State alertIdle;                /* 0x0A8 */
    char pad_B4[0xC];
    State idlePersonality;          /* 0x0C0 */
    char pad_CC[0x2C];
    MidgeCelebrate celebrate;       /* 0x0F8 */
    MidgeHack hack;                 /* 0x10C */
    State wander;                   /* 0x128 */
    char pad_134[0xC];
    State patrol;                   /* 0x140 */
    char pad_14C[0x18];
    State suspicious;               /* 0x164 */
    char pad_170[0x18];
    State defensive;                /* 0x188 */
    char pad_194[0x14];
    MidgeStomp stomp;               /* 0x1A8 */
    MidgeAlertChase alertChase;     /* 0x1E8 */
    State whistle;                  /* 0x204 */
    char pad_210[0xC];
    State fallIntoCombat;           /* 0x21C */
    GetHit getHit;                  /* 0x228 */
    State smallKnockback;           /* 0x23C */
    char pad_248[0x3C];
    State bigKnockback;             /* 0x284 */
    char pad_290[0x3C];
    State knucklesKnockback;        /* 0x2CC */
    char pad_2D8[0x30];
    MidgeTakeDown takeDown;         /* 0x308 */
    PlayAnimState death;            /* 0x32C */
    PlayAnimState respawn;          /* 0x33C */
    PlayAnimState returnHome;       /* 0x34C */
    State tangleVineTrap;           /* 0x35C */
    char pad_368[8];
    Hypnotized hypnotized;          /* 0x370 */
    State capturedClank;            /* 0x388 */
    MidgeIntroPath introPath;       /* 0x394 */
    ChaseAction chaseAction;        /* 0x3AC */
    MATRIX4 homeMatrix;             /* 0x3B0 */
    unsigned char hasPatrol;        /* 0x3F0 */
    unsigned char unk_3F1;          /* 0x3F1 */
    char pad_3F2[2];
    int unk_3F4;                    /* 0x3F4 */
} StaticMidgeContent;

extern int G_levelId;
extern VEC3 g_zeroVec3;

extern const char D_L19_002BC434[];
extern const char D_L19_002BC438[];
extern const char D_L19_002BC448[];
extern const char D_L19_002BC478[];
extern const char D_L19_002BC498[];
extern const char D_L19_002BC4B0[];
extern const char D_L19_002BC4C8[];
extern const char D_L19_002BC4E8[];
extern const char D_L19_002BC518[];
extern const char D_L19_002BC520[];
extern const char D_L19_002BC528[];
extern const char D_L19_002BC530[];
extern const char D_L19_002BC548[];
extern const char D_L19_002BC558[];
extern const char D_L19_002BC568[];
extern const char D_L19_002BC578[];
extern const char D_L19_002BC5B0[];
extern const char D_L19_002BC5D8[];
extern const char D_L19_002BC610[];
extern const char D_L19_002BC620[];
extern const char D_L19_002BC628[];
extern const char D_L19_002BC630[];
extern const char D_L19_002BC638[];
extern const char D_L19_002BC650[];
extern const char D_L19_002BC658[];
extern const char D_L19_003BF3C0[];
extern int D_L19_00278C08;

extern StaticMidgeContent *__18StaticMidgeContent(StaticMidgeContent *self);
extern void StaticMidge_PostAnimCallback__FP4Moby(Moby *moby);
extern void StaticMidge_Spawn__FP4Moby(Moby *moby);

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *moby));
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int classId, unsigned int level, int replay);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *position);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate,
                                                                      Moby *moby, int type,
                                                                      void *data);

extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);

extern void Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(State *self,
                                                                     const void *config,
                                                                     AlertBehaviorData *behavior,
                                                                     unsigned int flags);
extern void Init__27StaticMidge_IdlePersonalityPC15AlertIdleConfigP17AlertBehaviorDatafUi(
    State *self, const void *config, AlertBehaviorData *behavior, float chance, unsigned int flags);
extern void Init__22StaticMidge_ReturnHomePC18MidgeReturnHomeCfg(PlayAnimState *self,
                                                                const void *config);
extern void Init__12PlayAnimTurnPC18PlayAnimTurnConfig(MidgeCelebrate *self, const void *config);
extern void Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
    State *self, const void *config, Curve *curve, Navigate *navigate, const void *navigateParams,
    unsigned int flags, Moby *moby);
extern void Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(
    State *self, const void *config, AlertBehaviorData *behavior, Navigate *navigate, Moby *moby,
    unsigned char *flag, int enabled);
extern void Init__14AlertDefensivePC20AlertDefensiveConfigP17AlertBehaviorDataP8NavigateP4Mobyb(
    State *self, const void *config, AlertBehaviorData *behavior, Navigate *navigate, Moby *moby,
    int enabled);
extern void Init__18StaticMidge_StaticPC24StaticMidge_StaticConfigP11ChaseActionP14AlertStateData(
    State *self, const void *config, ChaseAction *action, AlertBehaviorData *behavior);
extern void Init__19StaticMidge_WhistlePC25ReallyBasicPlayAnimConfigP17AlertBehaviorData(
    State *self, const void *config, AlertBehaviorData *behavior);
extern void Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State(State *self,
                                                                          const void *config,
                                                                          Navigate *navigate,
                                                                          State *next);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(State *self,
                                                                          const void *config,
                                                                          Navigate *navigate);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(State *self, const void *config,
                                                                  State *next);
extern void Init__14BasicNavWanderPC20BasicNavWanderConfigP8NavigateP7Trigger(
    State *self, const void *config, Navigate *navigate, Trigger *trigger);

static __inline__ void ConstructContent(StaticMidgeContent *content)
{
    if (content != 0)
        __18StaticMidgeContent(content);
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

/* Leaves the spawning to the linked wave, or spawns at once without one. */
static __inline__ void AddToWave(MobyLink *link, Moby *enemy, void (*spawn)(Moby *moby))
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        if (((EnemyWaveState *)link->moby->state)->enemyCount < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(link->moby, enemy, spawn);
    } else if (spawn != 0) {
        spawn(enemy);
    }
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

static __inline__ void InitBehavior(AlertBehaviorData *self, const void *config, AlertData *alert)
{
    self->config = config;
    self->alert = alert;
}

static __inline__ void SetMoby(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

static __inline__ void InitPlayAnim(PlayAnimState *self, const void *config)
{
    self->config = config;
}

static __inline__ void InitCelebrate(MidgeCelebrate *self, const void *config)
{
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(self, config);
    self->timer = 0;
}

static __inline__ void InitHack(MidgeHack *self, const void *config, AlertBehaviorData *behavior,
                                float unk_18, unsigned int flags)
{
    self->unk_18 = unk_18;
    Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(&self->base, config, behavior, flags);
}

static __inline__ void InitAlertChase(MidgeAlertChase *self, const void *config,
                                      AlertBehaviorData *behavior, Navigate *navigate,
                                      ChaseAction *action)
{
    self->behavior = behavior;
    self->navigate = navigate;
    self->config = config;
    self->action = action;
}

static __inline__ void InitStomp(MidgeStomp *self, const void *config, const void *stompConfig,
                                 AlertBehaviorData *behavior, Navigate *navigate,
                                 unsigned int flags)
{
    self->stompConfig = stompConfig;
    self->unk_38 = 0;
    self->unk_2C = 0;
    self->unk_30 = 0;
    self->behavior = behavior;
    self->flags = flags;
    self->navigate = navigate;
    self->config = config;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
}

static __inline__ void InitGetHit(GetHit *self, const void *config, State *next)
{
    self->config = config;
    self->next = next;
}

static __inline__ void InitTakeDown(MidgeTakeDown *self, const void *config, Moby *unk_18,
                                    AlertData *alert, Moby *unk_14, unsigned char *waveIndex,
                                    Navigate *navigate)
{
    self->config = config;
    self->unk_18 = unk_18;
    self->alert = alert;
    self->unk_14 = unk_14;
    self->waveIndex = waveIndex;
    self->navigate = navigate;
}

static __inline__ void InitHypnotized(Hypnotized *self, const void *config, AlertData *alert)
{
    self->config = config;
    self->alert = alert;
    self->unk_14 = 0;
}

static __inline__ void InitIntroPath(MidgeIntroPath *self, const void *config, Navigate *navigate)
{
    self->config = config;
    self->navigate = navigate;
    self->unk_14 = 0;
    self->unk_15 = 0;
}

int StaticMidge_Init__FP4Moby(Moby *self)
{
    StaticMidgeContent *content = self->state;
    StaticMidgeParams *params = self->params;
    AlertBehaviorData *behavior;
    unsigned int flags;

    ConstructContent(content);
    content->unk_3F4 = 0;
    if (params->unk_38 == 0)
        return 1;
    ((TargetParams *)params->unk_38->params)->unk_10 = 1.25f;

    if (params->usesNavMesh) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navMeshData, &self->matrix.row[3]);
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 1,
                                                                   &content->navMeshData);
    } else {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 0, 0);
    }

    content->health = ENEMYSTATS_GetHealth__FUiUib(0xF29C4C65, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());
    CopyMatrix(&content->homeMatrix, &self->matrix);
    content->hasPatrol = params->patrolCurve != 0;
    self->unk_78_16 = 2;
    self->sub->postAnim = StaticMidge_PostAnimCallback__FP4Moby;

    InitAlert(&content->alert);
    behavior = &content->behavior;
    InitBehavior(behavior, D_L19_002BC4E8, &content->alert);
    behavior->unk_08 = params->unk_34;
    content->waveIndex = 0xFF;
    content->unk_54 = 0;

    flags = 1;
    if (params->unk_43)
        flags = 2;
    Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(&content->alertIdle, D_L19_002BC518,
                                                             behavior, flags);
    Init__27StaticMidge_IdlePersonalityPC15AlertIdleConfigP17AlertBehaviorDatafUi(
        &content->idlePersonality, D_L19_002BC520, behavior, 0.05f, flags);
    InitPlayAnim(&content->respawn, D_L19_002BC620);
    Init__22StaticMidge_ReturnHomePC18MidgeReturnHomeCfg(&content->returnHome, D_L19_002BC610);
    InitCelebrate(&content->celebrate, D_L19_002BC4B0);
    InitHack(&content->hack, D_L19_002BC528, behavior, 0.25f, flags);
    if (params->patrolCurve != 0) {
        Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
            &content->patrol, D_L19_003BF3C0, params->patrolCurve, &params->navigate,
            D_L19_002BC448, 0, 0);
    }
    Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(
        &content->suspicious, D_L19_002BC530, behavior, &params->navigate, 0, 0, 1);
    Init__14AlertDefensivePC20AlertDefensiveConfigP17AlertBehaviorDataP8NavigateP4Mobyb(
        &content->defensive, D_L19_002BC548, behavior, &params->navigate, params->defendTarget, 1);
    InitAlertChase(&content->alertChase, D_L19_002BC498, behavior, &params->navigate,
                   &content->chaseAction);
    Init__18StaticMidge_StaticPC24StaticMidge_StaticConfigP11ChaseActionP14AlertStateData(
        &content->midgeStatic, D_L19_002BC438, &content->chaseAction, behavior);
    InitStomp(&content->stomp, D_L19_002BC478, D_L19_002BC434, behavior, &params->navigate, flags);
    Init__19StaticMidge_WhistlePC25ReallyBasicPlayAnimConfigP17AlertBehaviorData(
        &content->whistle, D_L19_002BC650, behavior);
    InitGetHit(&content->getHit, D_L19_002BC568, 0);
    Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State(
        &content->bigKnockback, D_L19_002BC5D8, &params->navigate, 0);
    Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State(
        &content->smallKnockback, D_L19_002BC578, &params->navigate, 0);
    InitPlayAnim(&content->death, D_L19_002BC628);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(
        &content->knucklesKnockback, D_L19_002BC5B0, &params->navigate);
    InitTakeDown(&content->takeDown, D_L19_002BC558, behavior->unk_08, behavior->alert,
                 params->unk_38, &content->waveIndex, &params->navigate);
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(&content->tangleVineTrap, D_L19_002BC630,
                                                          &content->getHit.base);
    InitHypnotized(&content->hypnotized, D_L19_002BC638, &content->alert);

    SetMoby(&content->machine, self);
    if (params->introPath != 0) {
        InitIntroPath(&content->introPath, D_L19_002BC658, &params->navigate);
        Add__12StateMachineP5State(&content->machine, &content->introPath.base);
    }
    Add__12StateMachineP5State(&content->machine, &content->respawn.base);
    Add__12StateMachineP5State(&content->machine, &content->fallIntoCombat);
    Add__12StateMachineP5State(&content->machine, &content->alertIdle);
    Add__12StateMachineP5State(&content->machine, &content->idlePersonality);
    Add__12StateMachineP5State(&content->machine, &content->celebrate.base);
    Add__12StateMachineP5State(&content->machine, &content->hack.base);
    if (params->patrolCurve != 0)
        Add__12StateMachineP5State(&content->machine, &content->patrol);
    Add__12StateMachineP5State(&content->machine, &content->returnHome.base);
    if (params->wanders) {
        Init__14BasicNavWanderPC20BasicNavWanderConfigP8NavigateP7Trigger(
            &content->wander, D_L19_002BC4C8, &params->navigate, params->wanderTrigger);
        Add__12StateMachineP5State(&content->machine, &content->wander);
    }
    Add__12StateMachineP5State(&content->machine, &content->suspicious);
    Add__12StateMachineP5State(&content->machine, &content->defensive);
    Add__12StateMachineP5State(&content->machine, &content->alertChase.base);
    Add__12StateMachineP5State(&content->machine, &content->midgeStatic);
    Add__12StateMachineP5State(&content->machine, &content->stomp.base);
    Add__12StateMachineP5State(&content->machine, &content->whistle);
    if (params->hasClank)
        Add__12StateMachineP5State(&content->machine, &content->capturedClank);
    Add__12StateMachineP5State(&content->machine, &content->getHit.base);
    Add__12StateMachineP5State(&content->machine, &content->bigKnockback);
    Add__12StateMachineP5State(&content->machine, &content->smallKnockback);
    Add__12StateMachineP5State(&content->machine, &content->takeDown.base);
    Add__12StateMachineP5State(&content->machine, &content->death.base);
    Add__12StateMachineP5State(&content->machine, &content->knucklesKnockback);
    Add__12StateMachineP5State(&content->machine, &content->tangleVineTrap);
    Add__12StateMachineP5State(&content->machine, &content->hypnotized.base);

    Setup__12StateMachinePvi(&content->machine, content + 1, D_L19_00278C08);
    content->unk_3F1 = 0;
    AddToWave(&params->wave, self, StaticMidge_Spawn__FP4Moby);
    return 1;
}
