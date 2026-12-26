/* Drone_Init__FP4Moby -- 1588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a drone: its joints, health and navigation, its height above the
 * ground, the wave it belongs to, and the state machine with all its states.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                                /* 0x00 */
    float z;                                /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct Moby Moby;

typedef struct ANIM_Mixer {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);           /* 0xB0 */
    void (*modifyJoints)(Moby *moby);       /* 0xB4 */
} ANIM_Mixer;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[8];
    ANIM_Mixer *mixer;                      /* 0x48 */
    char pad_4C[8];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
};

typedef struct MobyLink {
    Moby *moby;                             /* 0x00 */
} MobyLink;

typedef struct Curve {
    int unk_00;                             /* 0x00 */
    VEC3 *points;                           /* 0x04 */
} Curve;

/* The placed parameters begin with the navigation data. */
typedef struct Navigate {
    char pad_00[0x18];
    int unk_18;                             /* 0x18 */
    char pad_1C[0x15];
    unsigned char unk_31;                   /* 0x31 */
    char pad_32[6];
    Moby *controller;                       /* 0x38 */
    Curve *patrolCurve;                     /* 0x3C */
    Curve *introCurve;                      /* 0x40 */
    unsigned char onNavMesh;                /* 0x44 */
    char pad_45[3];
    MobyLink wave;                          /* 0x48 */
} Navigate;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count;                    /* 0x68 */
} EnemyWaveState;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                     /* 0x0E */
    unsigned char grid;                     /* 0x0F */
    const Moby *owner;                      /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct Quat {
    float x, y, z, w;
} Quat;

typedef struct ANIM_Manipulator {
    char pad_00[0x34];
    Quat rotation;                          /* 0x34 */
    float blend;                            /* 0x44 */
} ANIM_Manipulator;

typedef struct BodyManipulator {
    char pad_00[0x34];
} BodyManipulator;

typedef struct NavMeshUserData {
    char pad_00[0x20];
} NavMeshUserData;

typedef struct HypnotizeData {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    VEC2 pos;                               /* 0x08 */
    int unk_10;                             /* 0x10 */
} HypnotizeData;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

/* One behaviour of an enemy; every kind of state derives from it. */
typedef struct State {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct BasicActivatedIdle {
    State base;                             /* 0x00 */
    char pad_0C[8];
} BasicActivatedIdle;

typedef struct EnemyPatrol {
    State base;                             /* 0x00 */
    char pad_0C[0x18];
} EnemyPatrol;

typedef struct Drone_Intro {
    State base;                             /* 0x00 */
    Curve *curve;                           /* 0x0C */
} Drone_Intro;

typedef struct Drone_Arm {
    State base;                             /* 0x00 */
    char pad_0C[8];
} Drone_Arm;

typedef struct FireProjectileWithTurn {
    State base;                             /* 0x00 */
    char pad_0C[0xC];
} FireProjectileWithTurn;

typedef struct Drone_Suspicious {
    State base;                             /* 0x00 */
    char pad_0C[8];
} Drone_Suspicious;

typedef struct Drone_GetHit {
    State base;                             /* 0x00 */
    const void *config;                     /* 0x0C */
    int unk_10;                             /* 0x10 */
} Drone_GetHit;

typedef struct BasicDeath {
    State base;                             /* 0x00 */
    char pad_0C[0xC];
} BasicDeath;

typedef struct DroneHypnotized {
    State base;                             /* 0x00 */
    const void *config;                     /* 0x0C */
    HypnotizeData *data;                    /* 0x10 */
    int unk_14;                             /* 0x14 */
} DroneHypnotized;

typedef struct KnucklesKnockback {
    State base;                             /* 0x00 */
    char pad_0C[0x30];
} KnucklesKnockback;

typedef struct StrafeController {
    State base;                             /* 0x00 */
    State *towardsTarget;                   /* 0x0C */
    State *betweenShots;                    /* 0x10 */
    State *fire;                            /* 0x14 */
    Navigate *navigate;                     /* 0x18 */
    char pad_1C[0x20];
    const void *config;                     /* 0x3C */
} StrafeController;

typedef struct StrafeTowardsTarget {
    State base;                             /* 0x00 */
    StrafeController *controller;           /* 0x0C */
} StrafeTowardsTarget;

typedef struct StrafeBetweenShots {
    State base;                             /* 0x00 */
    StrafeController *controller;           /* 0x0C */
    int unk_10;                             /* 0x10 */
} StrafeBetweenShots;

typedef struct DroneContent {
    float health;                           /* 0x000 */
    const void *vtbl;                       /* 0x004 */
    WorldGridTransientLink link;            /* 0x008 */
    HypnotizeData hypnotize;                /* 0x020 */
    NavMeshUserData navData;                /* 0x034 */
    int controllerSlot;                     /* 0x054 */
    ANIM_Manipulator gun;                   /* 0x058 */
    BodyManipulator body;                   /* 0x0A0 */
    VEC3 lastPos;                           /* 0x0D4 */
    VEC3 velocity;                          /* 0x0E0 */
    float hoverHeight;                      /* 0x0EC */
    int unk_F0;                             /* 0x0F0 */
    char pad_0F4;
    unsigned char active;                   /* 0x0F5 */
    unsigned char armed;                    /* 0x0F6 */
    char pad_0F7;
    int unk_F8;                             /* 0x0F8 */
    StateMachine machine;                   /* 0x0FC */
    BasicActivatedIdle idle;                /* 0x110 */
    EnemyPatrol patrol;                     /* 0x124 */
    Drone_Intro intro;                      /* 0x148 */
    Drone_Arm arm;                          /* 0x158 */
    Drone_Arm disarm;                       /* 0x16C */
    FireProjectileWithTurn fire;            /* 0x180 */
    Drone_Suspicious suspicious;            /* 0x198 */
    Drone_GetHit getHit;                    /* 0x1AC */
    BasicDeath death;                       /* 0x1C0 */
    DroneHypnotized hypnotized;             /* 0x1D8 */
    KnucklesKnockback knockback;            /* 0x1F0 */
    StrafeController strafe;                /* 0x22C */
    StrafeTowardsTarget strafeTowards;      /* 0x26C */
    StrafeBetweenShots strafeBetween;       /* 0x27C */
    int sound;                              /* 0x290 */
    char transientData[4];                  /* 0x294 */
} DroneContent;

typedef struct CollSurfaceInfo {
    int words[8];                           /* 0x00 */
} CollSurfaceInfo;

typedef struct IntSetting {
    int value;                              /* 0x00 */
} IntSetting;

typedef struct FloatSetting {
    float value;                            /* 0x00 */
} FloatSetting;

extern const VEC3 g_zeroVec3;
extern int G_levelId;
extern IntSetting D_L16_002762B8;
extern FloatSetting D_L16_002E4444;
extern const Quat D_L16_003B74B8;
extern const char D_L16_002B8AB8[];
extern const char D_L16_002B8B48[];
extern const char D_L16_002B8B50[];
extern const char D_L16_002B8B70[];
extern const char D_L16_002B8BC0[];
extern const char D_L16_002B8BD0[];
extern const char D_L16_002B8BE0[];
extern const char D_L16_002B8C00[];
extern const char D_L16_002B8C70[];
extern const char D_L16_002B8C88[];
extern const char D_L16_003B9680[];
extern const char D_L16_003B9698[];
extern const char D_L16_003B96B0[];

extern DroneContent *__12DroneContent(DroneContent *self);
extern void Drone_PostAnimCallback__FP4Moby(Moby *moby);
extern void Drone_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void Drone_Spawn__FP4Moby(Moby *moby);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(void *manipulator, unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer, void *manipulator);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type,
                                                                      void *data);
extern int rand(void);
extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
    float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category, int mask,
    Moby *filter);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*spawn)(Moby *));
extern void Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(BasicActivatedIdle *self,
                                                                         const void *config, State *next);
extern void Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
    EnemyPatrol *self, const void *config, Curve *curve, Navigate *navigate, const void *params,
    unsigned int flags, Moby *moby);
extern void Init__9Drone_ArmPC18PlayAnimTurnConfigP5State(Drone_Arm *self, const void *config, State *next);
extern void Init__11Drone_IntroP5Curve(Drone_Intro *self, Curve *curve);
extern void Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
    FireProjectileWithTurn *self, const void *config, const void *params, int flag);
extern void Init__16Drone_SuspiciousPC21DroneSuspiciousConfigP8Navigate(Drone_Suspicious *self, const void *config,
                                                                       Navigate *navigate);
extern void Init__10BasicDeathPC17BasicGetHitConfig(BasicDeath *self, const void *config);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(KnucklesKnockback *self,
                                                                          const void *config, Navigate *navigate);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(DroneContent *content)
{
    if (content != 0)
        __12DroneContent(content);
}

static __inline__ void Flatten(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ int HasPatrol(const Navigate *navigate)
{
    return navigate->patrolCurve != 0;
}

static __inline__ int HasIntro(const Navigate *navigate)
{
    return navigate->introCurve != 0;
}

static __inline__ void InitHypnotize(HypnotizeData *self)
{
    self->unk_10 = 0;
    Flatten(&self->pos, &g_zeroVec3);
    self->unk_00 = 0;
    self->unk_04 = 0;
}

static __inline__ float Random(float range, float min)
{
    return rand() * (1.0f / 2147483648.0f) * range + min;
}

/* The distance from a position down to the ground. */
static __inline__ float GetGroundDistance(const VEC4 *pos, Moby *moby)
{
    CollSurfaceInfo surface;
    float distance;

    MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
        &distance, &surface, (const VEC3 *)pos, pos->y - D_L16_002E4444.value, 8, 0, moby);
    return distance;
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Leaves the spawning to the wave the moby belongs to, or spawns it at once. */
static __inline__ void SpawnInWave(MobyLink *link, Moby *moby, void (*spawn)(Moby *))
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        if (((EnemyWaveState *)link->moby->state)->count < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(link->moby, moby, spawn);
    } else if (spawn != 0) {
        spawn(moby);
    }
}

static __inline__ void InitGetHit(Drone_GetHit *self, const void *config)
{
    self->config = config;
    self->unk_10 = 0;
}

static __inline__ void InitHypnotized(DroneHypnotized *self, const void *config, HypnotizeData *data)
{
    self->config = config;
    self->data = data;
    self->unk_14 = 0;
}

static __inline__ void InitStrafe(StrafeController *self, const void *config, Navigate *navigate,
                                  StrafeTowardsTarget *towards, StrafeBetweenShots *between, State *fire)
{
    self->config = config;
    self->navigate = navigate;
    self->towardsTarget = &towards->base;
    self->betweenShots = &between->base;
    self->fire = fire;
    towards->controller = self;
    between->controller = self;
}

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetPosition(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Drone_Init__FP4Moby(Moby *self)
{
    DroneContent *content = self->state;
    Navigate *navigate = self->params;
    StateMachine *machine;

    Construct(content);
    if (navigate->controller == 0)
        return 1;

    self->flags |= 0x1001000;
    self->drawDistance = 30;
    self->updateDistance = 30;
    self->mixer->postAnim = Drone_PostAnimCallback__FP4Moby;
    self->mixer->modifyJoints = Drone_ModifyJointsCallback__FP4Moby;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&content->gun, 1, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &content->gun);
    content->gun.rotation = D_L16_003B74B8;
    content->gun.blend = 0.0f;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&content->body, 0, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &content->body);

    content->health = ENEMYSTATS_GetHealth__FUiUib(0x19DFD3D4, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    if (navigate->onNavMesh && navigate->introCurve == 0) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->pos);
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 1, &content->navData);
    } else {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 0, 0);
    }
    content->sound = 0;
    navigate->unk_31 = 3;
    InitHypnotize(&content->hypnotize);
    content->armed = 0;

    content->hoverHeight = Random(0.4f, 0.1f);
    self->pos.y = self->pos.y - GetGroundDistance(&self->pos, self) + content->hoverHeight + 0.3f;
    content->unk_F0 = 0;
    InitTransient(&content->link, self);
    content->controllerSlot = 0xFF;
    SpawnInWave(&navigate->wave, self, Drone_Spawn__FP4Moby);

    Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(&content->idle, D_L16_002B8B48, 0);
    if (HasPatrol(navigate)) {
        Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
            &content->patrol, D_L16_002B8B50, navigate->patrolCurve, navigate, D_L16_002B8AB8, 0, 0);
        Init__9Drone_ArmPC18PlayAnimTurnConfigP5State(&content->disarm, D_L16_003B9698, &content->patrol.base);
    } else {
        Init__9Drone_ArmPC18PlayAnimTurnConfigP5State(&content->disarm, D_L16_003B9698, &content->idle.base);
    }
    if (HasIntro(navigate)) {
        Init__11Drone_IntroP5Curve(&content->intro, navigate->introCurve);
        SetPosition(&self->pos, navigate->introCurve->points);
        content->active = 0;
        content->unk_F8 = navigate->unk_18;
        navigate->unk_18 = 0;
    } else {
        content->unk_F8 = 0;
        content->active = 1;
    }
    Init__9Drone_ArmPC18PlayAnimTurnConfigP5State(&content->arm, D_L16_003B9680, &content->strafe.base);
    Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
        &content->fire, D_L16_002B8B70, D_L16_003B96B0, 1);
    Init__16Drone_SuspiciousPC21DroneSuspiciousConfigP8Navigate(&content->suspicious, D_L16_002B8BC0, navigate);
    InitGetHit(&content->getHit, D_L16_002B8BD0);
    Init__10BasicDeathPC17BasicGetHitConfig(&content->death, D_L16_002B8BE0);
    InitHypnotized(&content->hypnotized, D_L16_002B8C70, &content->hypnotize);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(&content->knockback, D_L16_002B8C88, navigate);
    InitStrafe(&content->strafe, D_L16_002B8C00, navigate, &content->strafeTowards, &content->strafeBetween,
               &content->fire.base);

    machine = &content->machine;
    Add__12StateMachineP5State(machine, &content->arm.base);
    Add__12StateMachineP5State(machine, &content->disarm.base);
    Add__12StateMachineP5State(machine, &content->fire.base);
    Add__12StateMachineP5State(machine, &content->strafeTowards.base);
    Add__12StateMachineP5State(machine, &content->strafeBetween.base);
    Add__12StateMachineP5State(machine, &content->idle.base);
    if (HasPatrol(navigate))
        Add__12StateMachineP5State(machine, &content->patrol.base);
    Add__12StateMachineP5State(machine, &content->suspicious.base);
    Add__12StateMachineP5State(machine, &content->strafe.base);
    Add__12StateMachineP5State(machine, &content->getHit.base);
    Add__12StateMachineP5State(machine, &content->death.base);
    Add__12StateMachineP5State(machine, &content->hypnotized.base);
    Add__12StateMachineP5State(machine, &content->knockback.base);
    if (HasIntro(navigate))
        Add__12StateMachineP5State(machine, &content->intro.base);
    machine->moby = self;
    Setup__12StateMachinePvi(machine, content->transientData, D_L16_002762B8.value);
    if (HasIntro(navigate))
        SetActiveState__12StateMachineP5State(machine, &content->intro.base);
    else if (HasPatrol(navigate))
        SetActiveState__12StateMachineP5State(machine, &content->patrol.base);
    else
        SetActiveState__12StateMachineP5State(machine, &content->idle.base);
    CopyPosition(&content->lastPos, &self->pos);
    CopyVec3(&content->velocity, &g_zeroVec3);
    return 1;
}
