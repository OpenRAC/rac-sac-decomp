/* RobotNinja_Init__FP4Moby -- 1928 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a robot ninja up: constructs its content, enters it in the dynamic world
 * grid and in its enemy wave, fills the alert data, adds every behaviour to the
 * state machine and picks the starting behaviour from the mode of the object.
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

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby;
struct ApeObj;

typedef struct ApeObjMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)(void *self, float time);   /* 0x04 */
} ApeObjMethod;

typedef struct ApeObj {
    char pad_00[0x24];
    ApeObjMethod *vtable;           /* 0x24 */
} ApeObj;

typedef struct MobySub {
    ApeObj *object;                 /* 0x00 */
    char pad_04[0xAC];
    void (*postAnim)(struct Moby *moby);        /* 0xB0 */
    void (*modifyJoints)(struct Moby *moby);    /* 0xB4 */
} MobySub;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[1];
    MobySub *sub;                   /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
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

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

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

typedef struct Trigger Trigger;
typedef struct Curve Curve;

typedef struct TargetParams {
    char pad_00[0x10];
    float unk_10;                   /* 0x10 */
} TargetParams;

typedef struct RobotNinjaParams {
    Navigate navigate;              /* 0x00 */
    VEC2 meleeRange;                /* 0x08 */
    Trigger *wanderTrigger;         /* 0x10 */
    char pad_14[0x20];
    Moby *unk_34;                   /* 0x34 */
    Moby *unk_38;                   /* 0x38 */
    Moby *sparPartner;              /* 0x3C */
    Curve *patrolCurve;             /* 0x40 */
    MobyLink wave;                  /* 0x44 */
} RobotNinjaParams;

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
    State *idle;                    /* 0x0C */
    State *defend;                  /* 0x10 */
    State *suspicious;              /* 0x14 */
    State *pursue;                  /* 0x18 */
} AlertBehaviorData;

typedef struct NinjaTakdown {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    unsigned char *waveIndex;       /* 0x10 */
    Moby *unk_14;                   /* 0x14 */
    Moby *unk_18;                   /* 0x18 */
    AlertData *alert;               /* 0x1C */
    Navigate *navigate;             /* 0x20 */
} NinjaTakdown;

typedef struct Hypnotized {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
    AlertData *alert;               /* 0x10 */
    int unk_14;                     /* 0x14 */
} Hypnotized;

/* Size of the working data the states share, kept behind the content. */
typedef struct StateSize {
    int size;                       /* 0x00 */
} StateSize;

typedef struct NinjaSmokeSpiralGroup {
    char pad_00[0x1C];
} NinjaSmokeSpiralGroup;

typedef struct RobotNinjaContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    StateMachine machine;           /* 0x020 */
    AlertData alert;                /* 0x034 */
    AlertBehaviorData behavior;     /* 0x048 */
    State alertIdle;                /* 0x064 */
    char pad_70[0xC];
    State ninjaSpar;                /* 0x07C */
    char pad_88[0x14];
    State alertPatrol;              /* 0x09C */
    char pad_A8[0x1C];
    State ninjaGoToTarget;          /* 0x0C4 */
    char pad_D0[0x18];
    State ninjaAttack;              /* 0x0E8 */
    char pad_F4[0xC];
    State ninjaEnterSkylight;       /* 0x100 */
    State ninjaDefend;              /* 0x10C */
    State alertGetHit;              /* 0x118 */
    char pad_124[0x10];
    State ninjaClimbRoof;           /* 0x134 */
    char pad_140[0xC];
    State ninjaSuspicious;          /* 0x14C */
    char pad_158[0x18];
    State ninjaDeath;               /* 0x170 */
    char pad_17C[0x10];
    State ninjaVanish;              /* 0x18C */
    char pad_198[0x8];
    State ninjaAppear;              /* 0x1A0 */
    char pad_1AC[0x8];
    State ninjaReset;               /* 0x1B4 */
    char pad_1C0[0x10];
    State ninjaWander;              /* 0x1D0 */
    char pad_1DC[0xC];
    State ninjaDestroy;             /* 0x1E8 */
    State tangleVineTrap;           /* 0x1F4 */
    char pad_200[0x8];
    State ninjaSleep;               /* 0x208 */
    char pad_214[0xC];
    State ninjaHideIdle;            /* 0x220 */
    NinjaSmokeSpiralGroup smoke;    /* 0x22C */
    NinjaTakdown ninjaTakdown;      /* 0x248 */
    Hypnotized hypnotized;          /* 0x26C */
    State ninjaBigKnockback;        /* 0x284 */
    char pad_290[0x3C];
    int unk_2CC;                    /* 0x2CC */
    unsigned char waveIndex;        /* 0x2D0 */
    signed char unk_2D1;            /* 0x2D1 */
    char pad_2D2[2];
    int unk_2D4;                    /* 0x2D4 */
} RobotNinjaContent;

extern WorldGrid G_dynaGrid[];
extern int G_levelId;
extern VEC3 g_zeroVec3;

extern const char D_L04_002CE228[];
extern const char D_L04_002CE2C8[];
extern const char D_L04_002CE2F8[];
extern const char D_L04_002CE300[];
extern const char D_L04_002CE320[];
extern const char D_L04_002CE358[];
extern const char D_L04_002CE370[];
extern const char D_L04_002CE388[];
extern const char D_L04_002CE3A0[];
extern const char D_L04_002CE3C0[];
extern const char D_L04_002CE3D8[];
extern const char D_L04_002CE3F0[];
extern const char D_L04_002CE408[];
extern const char D_L04_002CE458[];
extern const char D_L04_002CE468[];
extern const char D_L04_002CE480[];
extern char D_L04_003D1528[];
extern const char D_L04_0028AB90[];
extern int D_L04_0028AB84;
extern StateSize D_L04_0028AB88;

extern RobotNinjaContent *__17RobotNinjaContent(RobotNinjaContent *self);
extern void RobotNinja_PostAnimCallback__FP4Moby(Moby *moby);
extern void RobotNinja_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void RobotNinja_Spawn__FP4Moby(Moby *moby);
extern void RobotNinja_Moved__FP4Moby(Moby *moby);

extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *moby));
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int classId, unsigned int level, int replay);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate,
                                                                      Moby *moby, int type,
                                                                      void *data);
extern void NinjaSmokeSpiral_CreateGroup__FP21NinjaSmokeSpiralGroupPC22NinjaSmokeSpiralConfigiP4Moby(
    NinjaSmokeSpiralGroup *group, const void *config, int count, Moby *moby);

extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);

extern void Init__14BasicNavWanderPC20BasicNavWanderConfigP8NavigateP7Trigger(
    State *self, const void *config, Navigate *navigate, Trigger *trigger);
extern void Init__10NinjaReset(State *self);
extern void Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(State *self, const void *config,
                                                                State *next);
extern void Init__10NinjaDeathPC17BasicGetHitConfigP5State(State *self, const void *config,
                                                           State *next);
extern void Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(
    State *self, const void *config, AlertBehaviorData *behavior, Navigate *navigate, Moby *moby,
    unsigned char *flag, int enabled);
extern void Init__11AlertGetHitPC17BasicGetHitConfigP5StateP17AlertBehaviorData(
    State *self, const void *config, State *next, AlertBehaviorData *behavior);
extern void Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(State *self, const void *config,
                                                                State *next, VEC2 *range);
extern void Init__15NinjaGoToTargetP26BasicNavigateToPointConfigP17AlertBehaviorDataP8NavigateP5StateT414GoToPointFlags(
    State *self, void *config, AlertBehaviorData *behavior, Navigate *navigate, State *arrived,
    State *failed, int flags);
extern void Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(State *self,
                                                                     const void *config,
                                                                     AlertBehaviorData *behavior,
                                                                     unsigned int flags);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(State *self, const void *config,
                                                                  State *next);
extern void Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State(State *self,
                                                                          const void *config,
                                                                          Navigate *navigate,
                                                                          State *next);
extern void Init__9NinjaSparP17AlertBehaviorDataP13EnemyBehaviorP4Moby(State *self,
                                                                     AlertBehaviorData *behavior,
                                                                     State *next, Moby *partner);
extern void Init__11AlertPatrolPC17EnemyPatrolConfigP17AlertBehaviorDataP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
    State *self, const void *config, AlertBehaviorData *behavior, Curve *curve, Navigate *navigate,
    const void *navigateParams, unsigned int flags, Moby *moby);
extern void Init__14NinjaClimbRoof(State *self);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ void ConstructContent(RobotNinjaContent *content)
{
    if (content != 0)
        __17RobotNinjaContent(content);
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

static __inline__ void SetMoby(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

static __inline__ void InitTakdown(NinjaTakdown *self, const void *config, Moby *unk_18,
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

/* Puts the object and its attached model at one moment of an animation. */
static __inline__ void SnapAnim(Moby *moby, unsigned int anim, float time)
{
    ApeObj *object;

    MOBY_SnapMobyAnim__FP4MobyUif(moby, anim, time);
    object = moby->sub->object;
    if (object != 0)
        object->vtable[7].func((char *)object + object->vtable[7].delta, time);
}

int RobotNinja_Init__FP4Moby(Moby *self)
{
    RobotNinjaContent *content = self->state;
    RobotNinjaParams *params = self->params;
    AlertBehaviorData *behavior;

    ConstructContent(content);
    self->sub->postAnim = RobotNinja_PostAnimCallback__FP4Moby;
    self->sub->modifyJoints = RobotNinja_ModifyJointsCallback__FP4Moby;
    if (params->unk_34 == 0)
        return 0;
    if (params->unk_38 == 0)
        return 0;
    ((TargetParams *)params->unk_38->params)->unk_10 = 0.8f;

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x1010);

    content->waveIndex = 0xFF;
    AddToWave(&params->wave, self, RobotNinja_Spawn__FP4Moby);

    content->health = ENEMYSTATS_GetHealth__FUiUib(0x6132FFE8, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 0, 0);
    NinjaSmokeSpiral_CreateGroup__FP21NinjaSmokeSpiralGroupPC22NinjaSmokeSpiralConfigiP4Moby(
        &content->smoke, D_L04_002CE228, D_L04_0028AB84, self);
    content->unk_2D1 = -1;
    content->unk_2CC = 0;

    InitAlert(&content->alert);
    behavior = &content->behavior;
    behavior->config = D_L04_002CE2C8;
    behavior->suspicious = &content->ninjaSuspicious;
    behavior->defend = &content->ninjaDefend;
    behavior->pursue = &content->ninjaGoToTarget;
    behavior->alert = &content->alert;
    behavior->unk_08 = params->unk_34;

    SetMoby(&content->machine, self);
    Add__12StateMachineP5State(&content->machine, &content->ninjaHideIdle);
    Add__12StateMachineP5State(&content->machine, &content->ninjaDestroy);
    Add__12StateMachineP5State(&content->machine, &content->ninjaWander);
    Init__14BasicNavWanderPC20BasicNavWanderConfigP8NavigateP7Trigger(
        &content->ninjaWander, D_L04_002CE3A0, &params->navigate, params->wanderTrigger);
    Add__12StateMachineP5State(&content->machine, &content->ninjaReset);
    Init__10NinjaReset(&content->ninjaReset);
    Add__12StateMachineP5State(&content->machine, &content->ninjaVanish);
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(&content->ninjaVanish, D_L04_002CE358,
                                                        &content->ninjaAppear);
    Add__12StateMachineP5State(&content->machine, &content->ninjaAppear);
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(&content->ninjaAppear, D_L04_002CE370,
                                                        &content->ninjaGoToTarget);
    Add__12StateMachineP5State(&content->machine, &content->ninjaDeath);
    Init__10NinjaDeathPC17BasicGetHitConfigP5State(&content->ninjaDeath, D_L04_002CE3D8,
                                                   &content->ninjaVanish);
    Add__12StateMachineP5State(&content->machine, &content->ninjaSuspicious);
    Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(
        &content->ninjaSuspicious, D_L04_002CE388, behavior, &params->navigate, 0, 0, 1);
    Add__12StateMachineP5State(&content->machine, &content->alertGetHit);
    Init__11AlertGetHitPC17BasicGetHitConfigP5StateP17AlertBehaviorData(
        &content->alertGetHit, D_L04_002CE3C0, &content->ninjaGoToTarget, behavior);
    Add__12StateMachineP5State(&content->machine, &content->ninjaDefend);
    Add__12StateMachineP5State(&content->machine, &content->ninjaAttack);
    Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(
        &content->ninjaAttack, D_L04_002CE320, &content->ninjaGoToTarget, &params->meleeRange);
    Add__12StateMachineP5State(&content->machine, &content->ninjaGoToTarget);
    Init__15NinjaGoToTargetP26BasicNavigateToPointConfigP17AlertBehaviorDataP8NavigateP5StateT414GoToPointFlags(
        &content->ninjaGoToTarget, D_L04_003D1528, behavior, &params->navigate,
        &content->ninjaAttack, 0, 0);
    Add__12StateMachineP5State(&content->machine, &content->alertIdle);
    Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(&content->alertIdle, D_L04_002CE2F8,
                                                             behavior, 2);
    Add__12StateMachineP5State(&content->machine, &content->tangleVineTrap);
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(&content->tangleVineTrap, D_L04_002CE3F0,
                                                          &content->alertGetHit);
    Add__12StateMachineP5State(&content->machine, &content->ninjaTakdown.base);
    InitTakdown(&content->ninjaTakdown, D_L04_002CE458, behavior->unk_08, behavior->alert,
                params->unk_38, &content->waveIndex, &params->navigate);
    Add__12StateMachineP5State(&content->machine, &content->hypnotized.base);
    InitHypnotized(&content->hypnotized, D_L04_002CE468, &content->alert);
    Add__12StateMachineP5State(&content->machine, &content->ninjaBigKnockback);
    Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State(
        &content->ninjaBigKnockback, D_L04_002CE480, &params->navigate, &content->ninjaDeath);

    if (self->mode == 0)
        behavior->idle = &content->alertIdle;
    if (self->mode == 1) {
        Add__12StateMachineP5State(&content->machine, &content->ninjaSpar);
        Init__9NinjaSparP17AlertBehaviorDataP13EnemyBehaviorP4Moby(
            &content->ninjaSpar, behavior, &content->alertIdle, params->sparPartner);
        behavior->idle = &content->ninjaSpar;
    } else if (self->mode == 2) {
        Add__12StateMachineP5State(&content->machine, &content->alertPatrol);
        Init__11AlertPatrolPC17EnemyPatrolConfigP17AlertBehaviorDataP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
            &content->alertPatrol, D_L04_002CE300, behavior, params->patrolCurve,
            &params->navigate, D_L04_0028AB90, 0, 0);
        behavior->idle = &content->alertPatrol;
    } else if (self->mode == 3) {
        float time = 0.0f;

        Add__12StateMachineP5State(&content->machine, &content->ninjaEnterSkylight);
        SnapAnim(self, 9, time);
        self->flags |= 0x400;
        RobotNinja_Moved__FP4Moby(self);
        behavior->idle = &content->ninjaWander;
    } else if (self->mode == 4) {
        float time = 0.0f;

        Add__12StateMachineP5State(&content->machine, &content->ninjaClimbRoof);
        Init__14NinjaClimbRoof(&content->ninjaClimbRoof);
        behavior->idle = &content->ninjaWander;
        self->flags |= 0x20;
        SnapAnim(self, 10, time);
    } else if (self->mode == 5) {
        Add__12StateMachineP5State(&content->machine, &content->ninjaSleep);
        Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(&content->ninjaSleep,
                                                                 D_L04_002CE408, behavior, 2);
        behavior->idle = &content->ninjaSleep;
        behavior->suspicious = &content->ninjaReset;
    }

    self->unk_78_16 = 2;
    Setup__12StateMachinePvi(&content->machine, content + 1, D_L04_0028AB88.size);
    content->unk_2D4 = 0;
    return 1;
}
