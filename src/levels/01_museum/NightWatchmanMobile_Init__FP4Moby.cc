/* NightWatchmanMobile_Init__FP4Moby -- 2096 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a patrolling night watchman: his content, health and navigation, the alert data
 * he shares with his controller, every state his behaviour can take, his callbacks, and his
 * place in the grid of moving objects. As in the retail code, one field of the content (unk_090)
 * is cleared twice, by the construction and again at the end.
 */

struct VEC3 { float x, y, z; };
struct VEC2 { float x, y; };
struct VEC4 { float x, y, z, w; };

struct Moby;
struct WatchmanParams;

struct Animation {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);           /* 0xB0 */
    void (*modifyJoints)(Moby *moby);       /* 0xB4 */
};

struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                    /* 0x0C */
    int blocksPlayer;                 /* 0x10 */
    int blocksCamera;                 /* 0x14 */
    char pad_18[0x1C];
};

struct MobyType {
    char pad_00[4];
    MobyForm *forms;                  /* 0x04 */
    char pad_08[0x43];
    unsigned char category;           /* 0x4B */
};

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[3];
    Animation *animation;                   /* 0x48 */
    char pad_4C[8];
    WatchmanParams *params;                 /* 0x54 */
    class NightWatchmanMobileContent *content;  /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[4];
    unsigned int color;                     /* 0x6C */
    char pad_70[4];
    unsigned short drawFlags;               /* 0x74 */
    char pad_76[2];
    unsigned int unk_78_0 : 16;             /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

/* The navigation data comes first, the links of the watchman follow it. */
struct WatchmanParams {
    char navigate[0x34];
    Moby *alertController;                  /* 0x34 */
    Moby *controller;                       /* 0x38 */
    void *curve;                            /* 0x3C */
    Moby *defendPoint;                      /* 0x40 */
    unsigned char farSighted;               /* 0x44 */
    unsigned char firstVisit;               /* 0x45 */
    unsigned char useNavMesh;               /* 0x46 */
    char pad_47[5];
    float turnAngle;                        /* 0x4C, in degrees; 0 when he does not turn */
};

/* A moving object's entry in the world grid. */
struct GridEntry {
    unsigned short index;                   /* 0x00 */
    unsigned char kind;                     /* 0x02 */
    unsigned char grid;                     /* 0x03 */
    const Moby *moby;                       /* 0x04 */
};

struct WorldGrid {
    char pad_00[0x68];
};

struct State {
    char pad_00[0xC];
};

struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
};

struct AlertData {
    int unk_00;
    int unk_04;
    VEC2 pos;                         /* 0x08 */
    int alerted;                      /* 0x10 */
};

struct AlertBehaviorData {
    AlertData *data;                  /* 0x00 */
    const void *config;               /* 0x04 */
    Moby *controller;                 /* 0x08 */
    State *relaxed;                   /* 0x0C */
    State *defensive;                 /* 0x10 */
    State *suspicious;                /* 0x14 */
    State *attack;                    /* 0x18 */
};

struct AlertChase {
    State base;
    WatchmanParams *navigate;             /* 0x0C */
    const void *config;               /* 0x10 */
    int unk_14;
    State *next;                      /* 0x18 */
    Moby *controller;                 /* 0x1C */
    unsigned char *slot;              /* 0x20 */
    AlertBehaviorData *alert;         /* 0x24 */
    unsigned int alertFlags;          /* 0x28 */
};

struct AttackWait {
    State base;
    const void *config;               /* 0x0C */
    AlertBehaviorData *alert;         /* 0x10 */
};

struct FireProjectile {
    State base;
    const void *config;               /* 0x0C */
    State *next;                      /* 0x10 */
    unsigned int target;              /* 0x14 */
};

struct WatchmanFire {
    FireProjectile fire;
    AlertBehaviorData *alert;         /* 0x18 */
};

struct GetHit {
    State base;
    const void *config;               /* 0x0C */
    State *next;                      /* 0x10 */
};

struct AlertNotice {
    State base;
    AlertBehaviorData *alert;         /* 0x0C */
    const void *config;               /* 0x10 */
    int unk_14;
};

struct AlertTurnIdle {
    State base;
    const void *config;                     /* 0x0C */
    float angle;                            /* 0x10, in radians */
    AlertBehaviorData *alert;               /* 0x14 */
    unsigned int alertFlags;                /* 0x18 */
};

struct WatchmanSearch {
    State base;
    WatchmanParams *navigate;               /* 0x0C */
    const void *config;                     /* 0x10 */
    State *next;                            /* 0x14 */
    Moby *controller;                       /* 0x18 */
    unsigned char *slot;                    /* 0x1C */
    int unk_20;
    unsigned char unk_24;                   /* 0x24 */
    AlertBehaviorData *alert;               /* 0x28 */
};

struct WatchmanReturn {
    State base;
    WatchmanParams *navigate;               /* 0x0C */
    const void *config;                     /* 0x10 */
};

struct WatchmanDeath {
    State base;
    const void *config;                     /* 0x0C */
};

struct WatchmanMelee {
    State base;
    int unk_0C;
    const void *config;               /* 0x10 */
    State *next;                      /* 0x14 */
    AlertBehaviorData *alert;         /* 0x18 */
};

struct WatchmanTakeDown {
    State base;
    const void *config;               /* 0x0C */
    unsigned char *slot;              /* 0x10 */
    Moby *controller;                 /* 0x14 */
    Moby *alertController;            /* 0x18 */
    AlertData *data;                  /* 0x1C */
    WatchmanParams *navigate;             /* 0x20 */
};

struct AlertControllerWait {
    State base;
    Moby *controller;                 /* 0x0C */
    unsigned char *slot;              /* 0x10 */
    const void *config;               /* 0x14 */
    AlertBehaviorData *alert;         /* 0x18 */
    unsigned int alertFlags;          /* 0x1C */
};

struct Hypnotized {
    State base;
    const void *config;               /* 0x0C */
    AlertData *data;                  /* 0x10 */
    int unk_14;
};

struct Timers {
    int unk_00;
    int unk_04;
    int unk_08;
};

class MobyStateMachine;

/* What the content of every enemy begins with. */
class EnemyContent {
public:
    EnemyContent() {}
    virtual MobyStateMachine *GetEnemyStateMachine();
    virtual void SetCollisionFilter(int keep, int add);

    float health;                           /* 0x000 */
};

/* What the content of every night watchman begins with: his lamp. */
class NightWatchmanContent : public EnemyContent {
public:
    NightWatchmanContent() {}
    virtual void SetCollisionFilter(int keep, int add);

    VEC3 spotPosition;                      /* 0x008 */
    VEC3 spotDirection;                     /* 0x014 */
    VEC3 lampPosition;                      /* 0x020 */
};

class NightWatchmanMobileContent : public NightWatchmanContent {
public:
    /* The state machine and every state it can be in. */
    struct StateData {
        StateData();

        StateMachine machine;                   /* 0x000 */
        WatchmanTakeDown takeDown;              /* 0x014 */
        State idle;                             /* 0x038 */
        char pad_044[0xC];
        AlertTurnIdle turnIdle;                 /* 0x050 */
        State patrol;                           /* 0x06C */
        char pad_078[0x1C];
        State suspicious;                       /* 0x094 */
        char pad_0A0[0x18];
        State defensive;                        /* 0x0B8 */
        char pad_0C4[0x14];
        GetHit getHit;                          /* 0x0D8 */
        WatchmanDeath death;                    /* 0x0EC */
        WatchmanSearch search;                  /* 0x0FC */
        AttackWait attackWait;                  /* 0x128 */
        AlertChase chase;                       /* 0x13C */
        AlertControllerWait controllerWait;     /* 0x168 */
        WatchmanReturn returnHome;              /* 0x188 */
        WatchmanMelee melee;                    /* 0x19C */
        WatchmanFire fire;                      /* 0x1B8 */
        AlertNotice notice;                     /* 0x1D4 */
        State trap;                             /* 0x1EC */
        char pad_1F8[8];
        Hypnotized hypnotized;                  /* 0x200 */
        State knockback;                        /* 0x218 */
    };

    NightWatchmanMobileContent() : unk_090(0) {}
    void SetCardIsNew(unsigned char isNew) { cardIsNew = isNew; }
    void SetFlashlight(unsigned char on) { flashlightOn = on; }
    virtual MobyStateMachine *GetEnemyStateMachine();
    virtual void SetCollisionFilter(int keep, int add);

    GridEntry gridEntry;                    /* 0x02C */
    char navUserData[4];                    /* 0x034 */
    AlertData alertData;                    /* 0x038 */
    AlertBehaviorData alert;                /* 0x04C */
    int unk_068;                            /* 0x068 */
    char pad_06C[0xC];
    float phase;                            /* 0x078 */
    Timers timers;                          /* 0x07C */
    unsigned char cardIsNew;                /* 0x088, the light card has no start position yet */
    unsigned char flashlightOn;             /* 0x089 */
    char pad_08A[6];
    int unk_090;                            /* 0x090 */
    StateData states;                       /* 0x094 */
    char pad_2B8[0x30];
    unsigned char slot;                     /* 0x2E8 */
    char pad_2E9[3];
    char transient[4];                      /* 0x2EC */
};

extern "C" {
extern int G_levelId;
extern VEC3 g_zeroVec3;
extern WorldGrid G_dynaGrid[];
extern float D_L01_003B259C;
extern const char D_L01_002AD4B0[];
extern const char D_L01_002AD480[];
extern const char D_L01_002AD4E8[];
extern const char D_L01_002AD4E0[];
extern const char D_L01_002AD508[];
extern const char D_L01_002AD4F0[];
extern const char D_L01_002AD520[];
extern const char D_L01_002AD708[];
extern const char D_L01_002AD720[];
extern const char D_L01_002AD5C0[];
extern const char D_L01_002AD5B0[];
extern const char D_L01_002AD598[];
extern const char D_L01_002AD5D8[];
extern const char D_L01_002AD5D0[];
extern const char D_L01_002AD5E8[];
extern const char D_L01_002AD600[];
extern const char D_L01_002AD608[];
extern const char D_L01_002AD660[];
extern const char D_L01_002AD650[];
extern const char D_L01_002AD688[];
extern const char D_L01_002AD6A8[];
extern const char D_L01_002AD6B0[];
extern const char D_L01_002AD548[];
extern const char D_L01_002AD528[];
extern const char D_L01_002AD568[];

int rand();
void NightWatchmanRoot_Init__FP4Moby(Moby *moby);
void NightWatchmanMobile_ModifyJoints__FP4Moby(Moby *moby);
void NightWatchmanMobile_PostAnimCallback__FP4Moby(Moby *moby);
void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridEntry *entry,
    const VEC3 *min, const VEC3 *max, unsigned int attributes);
void CameraFader_Init__FP4Moby(Moby *moby);
int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
    WatchmanParams *navigate, float radius, float height);
int GLOBALVARS_IsInReplayMode__Fv();
int GLOBALVARS_GetHighestLevelCanGoTo__Fv();
float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(void *data, VEC4 *pos);
int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(WatchmanParams *navigate,
    Moby *moby, int type, void *data);
void Add__12StateMachineP5State(StateMachine *machine, State *state);
void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(State *self, const void *config,
    State *next);
void Init__14AlertDefensivePC20AlertDefensiveConfigP17AlertBehaviorDataP8NavigateP4Mobyb(
    State *self, const void *config, AlertBehaviorData *alert, WatchmanParams *navigate, Moby *point,
    int flag);
void Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(
    State *self, const void *config, AlertBehaviorData *alert, WatchmanParams *navigate,
    Moby *controller, unsigned char *slot, int flag);
void Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(FireProjectile *self,
    const void *config, State *next);
void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(State *self,
    const void *config, WatchmanParams *navigate);
void Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(State *self,
    const void *config, AlertBehaviorData *alert, unsigned int flags);
void Init__11AlertPatrolPC17EnemyPatrolConfigP17AlertBehaviorDataP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
    State *self, const void *config, AlertBehaviorData *alert, void *curve, WatchmanParams *navigate,
    const void *params, unsigned int flags, Moby *controller);
int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
}

/* Construction at a given place. */
inline void *operator new(unsigned int, void *place) throw()
{
    return place;
}

static inline void Flatten(VEC2 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->z;
}

static inline void InitAlertData(AlertData *data, const VEC3 *pos)
{
    data->alerted = 0;
    Flatten(&data->pos, pos);
    data->unk_00 = 0;
    data->unk_04 = 0;
}

static inline void InitTakeDown(WatchmanTakeDown *state, const void *config,
    unsigned char *slot, Moby *controller, Moby *alertController, AlertData *data, WatchmanParams *navigate)
{
    state->config = config;
    state->alertController = alertController;
    state->data = data;
    state->controller = controller;
    state->slot = slot;
    state->navigate = navigate;
}

static inline void InitChase(AlertChase *state, const void *config, AlertBehaviorData *alert,
    WatchmanParams *navigate, State *next, Moby *controller, unsigned char *slot, unsigned int alertFlags)
{
    state->config = config;
    state->alert = alert;
    state->alertFlags = alertFlags;
    state->navigate = navigate;
    state->unk_14 = 0;
    state->next = next;
    state->controller = controller;
    state->slot = slot;
}

static inline void InitGetHit(GetHit *state, const void *config, State *next)
{
    state->config = config;
    state->next = next;
}

static inline void InitNotice(AlertNotice *state, const void *config,
    AlertBehaviorData *alert)
{
    state->alert = alert;
    state->config = config;
    state->unk_14 = 0;
}

static inline void InitAttackWait(AttackWait *state, const void *config,
    AlertBehaviorData *alert)
{
    state->alert = alert;
    state->config = config;
}

static inline void InitFire(WatchmanFire *state, const void *config, State *next,
    AlertBehaviorData *alert)
{
    Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(&state->fire, config, next);
    state->fire.target = 0x80000001;
    state->alert = alert;
}

static inline void InitControllerWait(AlertControllerWait *state, const void *config,
    Moby *controller, unsigned char *slot, AlertBehaviorData *alert, unsigned int alertFlags)
{
    state->alert = alert;
    state->alertFlags = alertFlags;
    state->config = config;
    state->controller = controller;
    state->slot = slot;
}

static inline void InitHypnotized(Hypnotized *state, const void *config, AlertData *data)
{
    state->config = config;
    state->data = data;
    state->unk_14 = 0;
}

static inline void InitMelee(WatchmanMelee *state, const void *config, State *next,
    AlertBehaviorData *alert)
{
    state->config = config;
    state->alert = alert;
    state->next = next;
}

static inline void SetAlertStates(AlertBehaviorData *alert, State *suspicious, State *defensive, State *attack)
{
    alert->suspicious = suspicious;
    alert->defensive = defensive;
    alert->attack = attack;
}

static inline void InitTurnIdle(AlertTurnIdle *state, const void *config, AlertBehaviorData *alert, float angle,
    unsigned int alertFlags)
{
    state->config = config;
    state->alert = alert;
    state->angle = angle * 3.14159274f / 180.0f;
    state->alertFlags = alertFlags;
}

static inline void InitDeath(WatchmanDeath *state, const void *config)
{
    state->config = config;
}

static inline void InitSearch(WatchmanSearch *state, const void *config, AlertBehaviorData *alert,
    WatchmanParams *navigate, State *next, Moby *controller, unsigned char *slot, unsigned char flag)
{
    state->config = config;
    state->next = next;
    state->controller = controller;
    state->alert = alert;
    state->navigate = navigate;
    state->slot = slot;
    state->unk_20 = 0;
    state->unk_24 = flag;
}

static inline void InitReturn(WatchmanReturn *state, const void *config, WatchmanParams *navigate)
{
    state->config = config;
    state->navigate = navigate;
}

static inline void InitTimers(Timers *timers)
{
    timers->unk_00 = 0;
    timers->unk_04 = 0;
    timers->unk_08 = 0;
}

/* Collision attribute word of a moby, from its form, its type and its flags. */
static inline unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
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

static inline unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static inline int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void InsertEntry(GridEntry *entry, const VEC3 *min, const VEC3 *max, unsigned int attributes,
    int grid)
{
    entry->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], entry, min, max, attributes);
}

static inline void InitEntry(GridEntry *entry, const Moby *moby)
{
    entry->moby = moby;
    entry->kind = 2;
    entry->index = 0xFFFF;
}

static inline void AddEntry(GridEntry *entry, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, entry->moby))
        InsertEntry(entry, &min, &max, attributes, SelectGrid(&min, &max));
}

static inline void AddMoving(GridEntry *entry, const Moby *moby)
{
    AddEntry(entry, GetCollisionAttributes(moby) | 0x1010);
}

extern "C" int NightWatchmanMobile_Init__FP4Moby(Moby *self)
{
    WatchmanParams *params = self->params;
    NightWatchmanMobileContent *content = new (self->content) NightWatchmanMobileContent;
    AlertBehaviorData *alert;
    StateMachine *machine;
    Moby *controller;

    self->unk_78_16 = 2;
    NightWatchmanRoot_Init__FP4Moby(self);
    CameraFader_Init__FP4Moby(self);
    if (params->controller == 0)
        return 0;
    if (params->alertController == 0)
        return 0;
    if (params->defendPoint == 0)
        return 0;
    content->slot = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, self, params, 0.5f, 1.0f);
    if (params->useNavMesh) {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 1, content->navUserData);
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(content->navUserData, &self->pos);
    } else {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 0, 0);
    }
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x195FB77F, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    alert = &content->alert;
    InitAlertData(&content->alertData, &g_zeroVec3);
    SetAlertStates(alert, &content->states.suspicious, &content->states.defensive, &content->states.search.base);
    if (params->farSighted)
        alert->config = D_L01_002AD4B0;
    else
        alert->config = D_L01_002AD480;
    alert->data = &content->alertData;
    alert->controller = params->alertController;
    machine = &content->states.machine;
    machine->moby = self;
    if (params->firstVisit && GLOBALVARS_GetHighestLevelCanGoTo__Fv() == 1) {
        Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(&content->states.idle, D_L01_002AD4E8, alert, 2);
        Init__11AlertPatrolPC17EnemyPatrolConfigP17AlertBehaviorDataP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
            &content->states.patrol, D_L01_002AD548, alert, params->curve, params, D_L01_002AD568, 0,
            params->controller);
    } else {
        Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(&content->states.idle, D_L01_002AD4E0, alert, 2);
        Init__11AlertPatrolPC17EnemyPatrolConfigP17AlertBehaviorDataP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
            &content->states.patrol, D_L01_002AD528, alert, params->curve, params, D_L01_002AD568, 0,
            params->controller);
    }
    if (params->turnAngle != 0.0f)
        InitTurnIdle(&content->states.turnIdle, params->firstVisit ? D_L01_002AD508 : D_L01_002AD4F0, alert,
            params->turnAngle, 2);
    controller = params->controller;
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(&content->states.trap, D_L01_002AD520, &content->states.getHit.base);
    InitHypnotized(&content->states.hypnotized, D_L01_002AD708, &content->alertData);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(&content->states.knockback, D_L01_002AD720, params);
    InitGetHit(&content->states.getHit, D_L01_002AD5C0, 0);
    Init__14AlertDefensivePC20AlertDefensiveConfigP17AlertBehaviorDataP8NavigateP4Mobyb(&content->states.defensive,
        D_L01_002AD5B0, alert, params, params->defendPoint, 1);
    Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(&content->states.suspicious,
        D_L01_002AD598, alert, params, controller, &content->slot, 1);
    InitTakeDown(&content->states.takeDown, D_L01_002AD5D8, &content->slot, controller, alert->controller, alert->data,
        params);
    InitDeath(&content->states.death, D_L01_002AD5D0);
    InitSearch(&content->states.search, D_L01_002AD5E8, alert, params, &content->states.fire.fire.base, controller, &content->slot,
        1);
    InitAttackWait(&content->states.attackWait, D_L01_002AD600, alert);
    InitFire(&content->states.fire, D_L01_002AD608, 0, alert);
    InitMelee(&content->states.melee, D_L01_002AD660, &content->states.returnHome.base, alert);
    InitReturn(&content->states.returnHome, D_L01_002AD650, params);
    InitChase(&content->states.chase, D_L01_002AD688, alert, params, &content->states.controllerWait.base, params->controller,
        &content->slot, 2);
    InitControllerWait(&content->states.controllerWait, D_L01_002AD6A8, params->controller, &content->slot, alert, 2);
    InitNotice(&content->states.notice, D_L01_002AD6B0, alert);
    content->SetFlashlight(1);
    if (params->turnAngle != 0.0f) {
        Add__12StateMachineP5State(machine, &content->states.turnIdle.base);
        alert->relaxed = &content->states.turnIdle.base;
    } else {
        Add__12StateMachineP5State(machine, &content->states.idle);
        if (params->curve != 0)
            alert->relaxed = &content->states.patrol;
        else
            alert->relaxed = &content->states.idle;
    }
    Add__12StateMachineP5State(machine, &content->states.patrol);
    Add__12StateMachineP5State(machine, &content->states.defensive);
    Add__12StateMachineP5State(machine, &content->states.suspicious);
    Add__12StateMachineP5State(machine, &content->states.attackWait.base);
    Add__12StateMachineP5State(machine, &content->states.fire.fire.base);
    Add__12StateMachineP5State(machine, &content->states.search.base);
    Add__12StateMachineP5State(machine, &content->states.chase.base);
    Add__12StateMachineP5State(machine, &content->states.controllerWait.base);
    Add__12StateMachineP5State(machine, &content->states.returnHome.base);
    Add__12StateMachineP5State(machine, &content->states.melee.base);
    Add__12StateMachineP5State(machine, &content->states.notice.base);
    Add__12StateMachineP5State(machine, &content->states.getHit.base);
    Add__12StateMachineP5State(machine, &content->states.death.base);
    Add__12StateMachineP5State(machine, &content->states.takeDown.base);
    Add__12StateMachineP5State(machine, &content->states.trap);
    Add__12StateMachineP5State(machine, &content->states.hypnotized.base);
    Add__12StateMachineP5State(machine, &content->states.knockback);
    Setup__12StateMachinePvi(machine, content->transient, (int)D_L01_003B259C);
    SetActiveState__12StateMachineP5State(machine, alert->relaxed);
    InitEntry(&content->gridEntry, self);
    AddMoving(&content->gridEntry, self);
    self->animation->postAnim = NightWatchmanMobile_PostAnimCallback__FP4Moby;
    self->animation->modifyJoints = NightWatchmanMobile_ModifyJoints__FP4Moby;
    content->unk_068 = 0;
    self->drawFlags = 8;
    content->SetCardIsNew(1);
    InitTimers(&content->timers);
    content->phase = rand() * 4.65661287e-10f;
    content->unk_090 = 0;
    self->color = 0xFFAAAAAA;
    return 1;
}
