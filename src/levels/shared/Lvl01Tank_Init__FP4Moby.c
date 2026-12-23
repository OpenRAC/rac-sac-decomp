/* Lvl01Tank_Init__FP4Moby -- 2040 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a tank: its controller, navigation, health and alert data, every
 * state of its state machine and its entry in the dynamic world grid.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;
typedef struct TankParams TankParams;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);     /* +0xB0 */
    void (*modifyJoints)(Moby *moby); /* +0xB4 */
} Sub;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                    /* +0x0C */
    int blocksPlayer;                 /* +0x10 */
    int blocksCamera;                 /* +0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                  /* +0x04 */
    char pad_08[0x43];
    unsigned char category;           /* +0x4B */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                         /* +0x30 */
    MobyType *type;                   /* +0x40 */
    unsigned char form;               /* +0x44 */
    char pad_45[3];
    Sub *sub;                         /* +0x48 */
    char pad_4C[8];
    TankParams *params;               /* +0x54 */
    struct Lvl01TankContent *content; /* +0x58 */
    char pad_5C[8];
    unsigned int flags;               /* +0x64 */
    char pad_68[0x10];
    unsigned int unk_78_0 : 16;       /* +0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

/* The navigation data comes first, the links of the tank follow it. */
struct TankParams {
    char navigate[0x34];
    Moby *alertController;            /* +0x34 */
    Moby *controller;                 /* +0x38 */
    void *curve;                      /* +0x3C */
    Moby *defendPoint;                /* +0x40 */
    unsigned char firstVisit;         /* +0x44 */
    char pad_45[3];
    Moby *balcony;                    /* +0x48 */
    unsigned char stationary;         /* +0x4C */
    unsigned char useNavMesh;         /* +0x4D */
};

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* +0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* +0x0E */
    unsigned char grid;                       /* +0x0F */
    const Moby *owner;                        /* +0x10 */
    struct WorldGridTransientLink **previous; /* +0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct AlertData {
    int unk_00;
    int unk_04;
    VEC2 pos;                         /* +0x08 */
    int alerted;                      /* +0x10 */
} AlertData;

typedef struct AlertBehaviorData {
    AlertData *data;                  /* +0x00 */
    const void *config;               /* +0x04 */
    Moby *controller;                 /* +0x08 */
    State *relaxed;                   /* +0x0C */
    State *defensive;                 /* +0x10 */
    State *suspicious;                /* +0x14 */
    State *attack;                    /* +0x18 */
} AlertBehaviorData;

typedef struct MoveToFirePos {
    State base;
    TankParams *navigate;             /* +0x0C */
    const void *config;               /* +0x10 */
    Moby *controller;                 /* +0x14 */
    unsigned char *slot;              /* +0x18 */
    State *next;                      /* +0x1C */
    AlertBehaviorData *alert;         /* +0x20 */
} MoveToFirePos;

typedef struct AlertChase {
    State base;
    TankParams *navigate;             /* +0x0C */
    const void *config;               /* +0x10 */
    int unk_14;
    State *next;                      /* +0x18 */
    Moby *controller;                 /* +0x1C */
    unsigned char *slot;              /* +0x20 */
    AlertBehaviorData *alert;         /* +0x24 */
    unsigned int alertFlags;          /* +0x28 */
} AlertChase;

typedef struct AttackWait {
    State base;
    const void *config;               /* +0x0C */
    AlertBehaviorData *alert;         /* +0x10 */
} AttackWait;

typedef struct FireProjectile {
    State base;
    const void *config;               /* +0x0C */
    State *next;                      /* +0x10 */
    unsigned int target;              /* +0x14 */
} FireProjectile;

typedef struct TankSnipe {
    FireProjectile fire;
    AlertBehaviorData *alert;         /* +0x18 */
} TankSnipe;

typedef struct GetHit {
    State base;
    const void *config;               /* +0x0C */
    State *next;                      /* +0x10 */
} GetHit;

typedef struct AlertNotice {
    State base;
    AlertBehaviorData *alert;         /* +0x0C */
    const void *config;               /* +0x10 */
    int unk_14;
} AlertNotice;

typedef struct TankMelee {
    State base;
    int unk_0C;
    const void *config;               /* +0x10 */
    State *next;                      /* +0x14 */
    AlertBehaviorData *alert;         /* +0x18 */
} TankMelee;

typedef struct BalconyTrap {
    State base;
    char pad_0C[8];
    State *death;                     /* +0x14 */
} BalconyTrap;

typedef struct TankTakeDown {
    State base;
    const void *config;               /* +0x0C */
    unsigned char *slot;              /* +0x10 */
    Moby *controller;                 /* +0x14 */
    Moby *alertController;            /* +0x18 */
    AlertData *data;                  /* +0x1C */
    TankParams *navigate;             /* +0x20 */
} TankTakeDown;

typedef struct AlertControllerWait {
    State base;
    Moby *controller;                 /* +0x0C */
    unsigned char *slot;              /* +0x10 */
    const void *config;               /* +0x14 */
    AlertBehaviorData *alert;         /* +0x18 */
    unsigned int alertFlags;          /* +0x1C */
} AlertControllerWait;

typedef struct Hypnotized {
    State base;
    const void *config;               /* +0x0C */
    AlertData *data;                  /* +0x10 */
    int unk_14;
} Hypnotized;

typedef struct Lvl01TankContent {
    float health;                     /* +0x000 */
    const void *vtbl;                 /* +0x004 */
    WorldGridTransientLink link;      /* +0x008 */
    StateMachine machine;             /* +0x020 */
    AlertData alertData;              /* +0x034 */
    AlertBehaviorData alert;          /* +0x048 */
    State idle;                       /* +0x064 */
    char pad_070[0xC];
    State patrol;                     /* +0x07C */
    char pad_088[0x1C];
    State suspicious;                 /* +0x0A4 */
    char pad_0B0[0x18];
    State defensive;                  /* +0x0C8 */
    char pad_0D4[0x14];
    MoveToFirePos moveToFirePos;      /* +0x0E8 */
    AlertChase chase;                 /* +0x10C */
    AttackWait attackWait;            /* +0x138 */
    FireProjectile attack;            /* +0x14C */
    TankSnipe snipe;                  /* +0x164 */
    GetHit getHit;                    /* +0x180 */
    State death;                      /* +0x194 */
    char pad_1A0[0x1C];
    AlertNotice notice;               /* +0x1BC */
    TankMelee melee;                  /* +0x1D4 */
    BalconyTrap trap;                 /* +0x1F0 */
    State respawnPath;                /* +0x208 */
    char pad_214[0x20];
    TankTakeDown takeDown;            /* +0x234 */
    AlertControllerWait controllerWait; /* +0x258 */
    AttackWait losCheck;              /* +0x278 */
    Hypnotized hypnotized;            /* +0x28C */
    State knockback;                  /* +0x2A4 */
    char pad_2B0[0x30];
    unsigned char navUserData[3];     /* +0x2E0 */
    unsigned char slot;               /* +0x2E3 */
    int unk_2E4;                      /* +0x2E4 */
    char transient[4];                /* +0x2E8 */
} Lvl01TankContent;

/* Shared size of the transient state data. */
typedef struct TransientSize {
    int size;
} TransientSize;

extern int G_levelId;
extern VEC3 g_zeroVec3;
extern WorldGrid G_dynaGrid[];
extern TransientSize D_L01_0026C4CC;
extern const char D_L01_002AC8F0[];
extern const char D_L01_002AC8F8[];
extern const char D_L01_002AC928[];
extern const char D_L01_002AC930[];
extern const char D_L01_002AC950[];
extern const char D_L01_002AC958[];
extern const char D_L01_002AC978[];
extern const char D_L01_002AC990[];
extern const char D_L01_002ACA20[];
extern const char D_L01_002ACA38[];
extern const char D_L01_002ACA58[];
extern const char D_L01_002ACAA0[];
extern const char D_L01_002ACAB8[];
extern const char D_L01_002ACAC8[];
extern const char D_L01_002ACAF0[];
extern const char D_L01_002ACB00[];
extern const char D_L01_002ACB08[];
extern const char D_L01_002ACB10[];
extern const char D_L01_002ACB20[];
extern const char D_L01_002ACB30[];
extern const char D_L01_002ACB38[];
extern const char D_L01_002ACB60[];

extern Lvl01TankContent *__16Lvl01TankContent(Lvl01TankContent *self);
extern void CameraFader_Init__FP4Moby(Moby *moby);
extern void ENEMYSHARED_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void Lvl01Tank_PostAnimCallback__FP4Moby(Moby *moby);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
    TankParams *navigate, float radius, float height);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern int GLOBALVARS_GetHighestLevelCanGoTo__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(void *data, VEC4 *pos);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(TankParams *navigate,
    Moby *moby, int type, void *data);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Init__12BalconyDeathPC22ReallyBasicDeathConfigP4MobyP5StateT3(State *self,
    const void *config, Moby *balcony, State *trap, State *respawn);
extern void Init__18BalconyRespawnPathP8NavigatePC14NavigateParamsUiPC4VEC3PC4Moby(State *self,
    TankParams *navigate, const void *config, unsigned int flags, const VEC3 *pos,
    const Moby *balcony);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(State *self, const void *config,
    State *next);
extern void Init__14AlertDefensivePC20AlertDefensiveConfigP17AlertBehaviorDataP8NavigateP4Mobyb(
    State *self, const void *config, AlertBehaviorData *alert, TankParams *navigate, Moby *point,
    int flag);
extern void Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(
    State *self, const void *config, AlertBehaviorData *alert, TankParams *navigate,
    Moby *controller, unsigned char *slot, int flag);
extern void Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(FireProjectile *self,
    const void *config, State *next);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(State *self,
    const void *config, TankParams *navigate);
extern void Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(State *self,
    const void *config, AlertBehaviorData *alert, unsigned int flags);
extern void Init__11AlertPatrolPC17EnemyPatrolConfigP17AlertBehaviorDataP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
    State *self, const void *config, AlertBehaviorData *alert, void *curve, TankParams *navigate,
    const void *params, unsigned int flags, Moby *controller);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid,
    WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

/* Placement new: the constructor runs only for a non-null address, which is the result. */
static __inline__ Lvl01TankContent *Construct(Lvl01TankContent *content)
{
    if (content != 0)
        __16Lvl01TankContent(content);
    return content;
}

/* Takes the ground plane part of a position. */
static __inline__ void Flatten(VEC2 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->z;
}

static __inline__ void InitAlertData(AlertData *data, const VEC3 *pos)
{
    data->alerted = 0;
    Flatten(&data->pos, pos);
    data->unk_00 = 0;
    data->unk_04 = 0;
}

static __inline__ void InitAlertBehavior(AlertBehaviorData *alert, AlertData *data,
    const void *config, State *suspicious, State *defensive, State *attack)
{
    alert->config = config;
    alert->suspicious = suspicious;
    alert->defensive = defensive;
    alert->attack = attack;
    alert->data = data;
}

static __inline__ void InitMoveToFirePos(MoveToFirePos *state, const void *config,
    AlertBehaviorData *alert, TankParams *navigate, Moby *controller, unsigned char *slot, State *next)
{
    state->config = config;
    state->alert = alert;
    state->navigate = navigate;
    state->controller = controller;
    state->slot = slot;
    state->next = next;
}

static __inline__ void InitChase(AlertChase *state, const void *config, AlertBehaviorData *alert,
    TankParams *navigate, State *next, Moby *controller, unsigned char *slot, unsigned int alertFlags)
{
    state->config = config;
    state->alert = alert;
    state->navigate = navigate;
    state->unk_14 = 0;
    state->next = next;
    state->alertFlags = alertFlags;
    state->controller = controller;
    state->slot = slot;
}

static __inline__ void InitGetHit(GetHit *state, const void *config, State *next)
{
    state->config = config;
    state->next = next;
}

static __inline__ void InitTrap(BalconyTrap *state, const void *config, State *next, State *death)
{
    state->death = death;
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(&state->base, config, next);
}

static __inline__ void InitNotice(AlertNotice *state, const void *config,
    AlertBehaviorData *alert)
{
    state->alert = alert;
    state->config = config;
    state->unk_14 = 0;
}

static __inline__ void InitTakeDown(TankTakeDown *state, AlertData *data, const void *config,
    unsigned char *slot, Moby *controller, Moby *alertController, TankParams *navigate)
{
    state->config = config;
    state->alertController = alertController;
    state->data = data;
    state->controller = controller;
    state->slot = slot;
    state->navigate = navigate;
}

static __inline__ void InitAttackWait(AttackWait *state, const void *config,
    AlertBehaviorData *alert)
{
    state->alert = alert;
    state->config = config;
}

static __inline__ void InitSnipe(TankSnipe *state, const void *config, State *next,
    AlertBehaviorData *alert)
{
    Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(&state->fire, config, next);
    state->fire.target = 0x80000001;
    state->alert = alert;
}

static __inline__ void InitControllerWait(AlertControllerWait *state, const void *config,
    Moby *controller, unsigned char *slot, AlertBehaviorData *alert, unsigned int alertFlags)
{
    state->alert = alert;
    state->controller = controller;
    state->alertFlags = alertFlags;
    state->config = config;
    state->slot = slot;
}

static __inline__ void InitHypnotized(Hypnotized *state, const void *config, AlertData *data)
{
    state->config = config;
    state->data = data;
    state->unk_14 = 0;
}

static __inline__ void InitMelee(TankMelee *state, const void *config, State *next,
    AlertBehaviorData *alert)
{
    state->config = config;
    state->alert = alert;
    state->next = next;
}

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

static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int Lvl01Tank_Init__FP4Moby(Moby *self)
{
    Lvl01TankContent *content;
    TankParams *params = self->params;
    AlertBehaviorData *alert;
    StateMachine *machine;

    content = Construct(self->content);
    self->unk_78_16 = 2;
    CameraFader_Init__FP4Moby(self);
    if (params->controller == 0) {
        return 0;
    }
    if (params->alertController == 0) {
        return 0;
    }
    if (params->defendPoint == 0) {
        return 0;
    }
    if (params->balcony != 0) {
        params->stationary = 1;
    }
    content->unk_2E4 = 0;
    content->slot = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, self, params,
        0.5f, 1.0f);
    if (params->useNavMesh) {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 1,
            content->navUserData);
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(content->navUserData, &self->pos);
    } else {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 0, 0);
    }
    content->health = ENEMYSTATS_GetHealth__FUiUib(0xECB512FB, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());

    alert = &content->alert;
    InitAlertData(&content->alertData, &g_zeroVec3);
    InitAlertBehavior(alert, &content->alertData, D_L01_002AC8F8, &content->suspicious,
        &content->defensive, &content->attack.base);
    alert->controller = params->alertController;
    {
        Moby *controller = params->controller;

        InitMoveToFirePos(&content->moveToFirePos, D_L01_002ACAC8, alert, params, controller,
            &content->slot, 0);
        InitChase(&content->chase, D_L01_002ACA38, alert, params, &content->controllerWait.base,
            controller, &content->slot, 2);
        InitGetHit(&content->getHit, D_L01_002ACAF0, 0);
        Init__12BalconyDeathPC22ReallyBasicDeathConfigP4MobyP5StateT3(&content->death,
            D_L01_002ACB00, params->balcony, &content->trap.base, &content->respawnPath);
        Init__18BalconyRespawnPathP8NavigatePC14NavigateParamsUiPC4VEC3PC4Moby(&content->respawnPath,
            params, D_L01_002AC990, 0xB, (const VEC3 *)&self->pos, params->balcony);
        InitTrap(&content->trap, D_L01_002ACB08, &content->getHit.base, &content->death);
        InitNotice(&content->notice, D_L01_002ACAB8, alert);
        InitTakeDown(&content->takeDown, alert->data, D_L01_002ACB20, &content->slot,
            params->controller, alert->controller, params);
        InitAttackWait(&content->attackWait, D_L01_002AC8F0, alert);
        Init__14AlertDefensivePC20AlertDefensiveConfigP17AlertBehaviorDataP8NavigateP4Mobyb(
            &content->defensive, D_L01_002ACB10, alert, params, params->defendPoint, 1);
        Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(&content->attack,
            D_L01_002ACAA0, 0);
        InitSnipe(&content->snipe, D_L01_002ACA58, 0, alert);
        Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(
            &content->suspicious, D_L01_002ACA20, alert, params, controller, &content->slot,
            1);
        InitControllerWait(&content->controllerWait, D_L01_002ACB30, controller, &content->slot,
            alert, 2);
        InitAttackWait(&content->losCheck, D_L01_002AC8F0, alert);
        InitHypnotized(&content->hypnotized, D_L01_002AC978, &content->alertData);
        Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(&content->knockback,
            D_L01_002ACB60, params);
        if (params->firstVisit && GLOBALVARS_GetHighestLevelCanGoTo__Fv() == 1) {
            Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(&content->idle,
                D_L01_002AC950,
                alert, 2);
            Init__11AlertPatrolPC17EnemyPatrolConfigP17AlertBehaviorDataP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
                &content->patrol, D_L01_002AC958, alert, params->curve, params, D_L01_002AC990, 0,
                controller);
        } else {
            Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(&content->idle,
                D_L01_002AC928,
                alert, 2);
            Init__11AlertPatrolPC17EnemyPatrolConfigP17AlertBehaviorDataP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
                &content->patrol, D_L01_002AC930, alert, params->curve, params, D_L01_002AC990, 0,
                controller);
        }
    }
    InitMelee(&content->melee, D_L01_002ACB38, 0, alert);

    machine = &content->machine;
    machine->moby = self;
    Add__12StateMachineP5State(machine, &content->respawnPath);
    Add__12StateMachineP5State(machine, &content->idle);
    if (params->stationary) {
        Add__12StateMachineP5State(machine, &content->attackWait.base);
        Add__12StateMachineP5State(machine, &content->attack.base);
        Add__12StateMachineP5State(machine, &content->losCheck.base);
        Add__12StateMachineP5State(machine, &content->notice.base);
    } else {
        Add__12StateMachineP5State(machine, &content->patrol);
        Add__12StateMachineP5State(machine, &content->defensive);
        Add__12StateMachineP5State(machine, &content->suspicious);
        Add__12StateMachineP5State(machine, &content->attackWait.base);
        Add__12StateMachineP5State(machine, &content->attack.base);
        Add__12StateMachineP5State(machine, &content->moveToFirePos.base);
        Add__12StateMachineP5State(machine, &content->chase.base);
        Add__12StateMachineP5State(machine, &content->controllerWait.base);
        Add__12StateMachineP5State(machine, &content->melee.base);
        Add__12StateMachineP5State(machine, &content->notice.base);
    }
    Add__12StateMachineP5State(machine, &content->getHit.base);
    Add__12StateMachineP5State(machine, &content->death);
    Add__12StateMachineP5State(machine, &content->trap.base);
    Add__12StateMachineP5State(machine, &content->takeDown.base);
    Add__12StateMachineP5State(machine, &content->hypnotized.base);
    Add__12StateMachineP5State(machine, &content->knockback);
    Setup__12StateMachinePvi(machine, content->transient, D_L01_0026C4CC.size);
    if (params->curve != 0) {
        SetActiveState__12StateMachineP5State(machine, &content->patrol);
        alert->relaxed = &content->patrol;
    } else {
        SetActiveState__12StateMachineP5State(machine, &content->idle);
        alert->relaxed = &content->idle;
    }

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x1010);
    self->sub->postAnim = Lvl01Tank_PostAnimCallback__FP4Moby;
    self->sub->modifyJoints = ENEMYSHARED_ModifyJointsCallback__FP4Moby;
    return 1;
}
