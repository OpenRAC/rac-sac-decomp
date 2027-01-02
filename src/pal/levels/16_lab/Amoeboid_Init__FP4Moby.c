/* Amoeboid_Init__FP4Moby -- 1524 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up a large amoeboid: constructs its content, registers the states of its
 * state machine with their configurations and joins the wave it is linked to.
 */

typedef struct VEC2 { float x, z; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
struct Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);        /* 0xB0 */
    void (*modifyJointsCallback)(struct Moby *moby);    /* 0xB4 */
} MobyAnim;

typedef struct ApeObj {
    char pad_00[0x118];
    unsigned int groupMask;         /* 0x118 */
} ApeObj;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    unsigned char unk_47;           /* 0x47 */
    MobyAnim *anim;                 /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short groupMask;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int unk_7A : 4;        /* 0x7A */
    unsigned int unk_7A_4 : 12;
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

/* The part of the wave moby's state that is used here. */
typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count;            /* 0x68 */
} EnemyWaveState;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    Moby *owner;                    /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct NavMeshUserData {
    char pad_00[3];
} NavMeshUserData;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

/* One behaviour of an enemy; every kind of state derives from it. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct ConfigData {
    int unk_00;                     /* 0x00 */
} ConfigData;

typedef struct PlayAnimTurn {
    State base;                     /* 0x00 */
    char pad_0C[4];
} PlayAnimTurn;

typedef struct TangleVineTrap {
    State base;                     /* 0x00 */
    char pad_0C[8];
} TangleVineTrap;

typedef struct HypnotizedData {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    VEC2 dir;                       /* 0x08 */
    int unk_10;                     /* 0x10 */
} HypnotizedData;

typedef struct Hypnotized {
    State base;                     /* 0x00 */
    const ConfigData *config;       /* 0x0C */
    HypnotizedData *data;           /* 0x10 */
    State *next;                    /* 0x14 */
} Hypnotized;

typedef struct KnucklesKnockback {
    State base;                     /* 0x00 */
    char pad_0C[0x30];
} KnucklesKnockback;

/* Room a state machine of this enemy needs for the data of its current state. */
typedef struct TransientSize {
    int value;                      /* 0x00 */
} TransientSize;

typedef struct Curve Curve;

typedef struct Navigate {
    char pad_00[0x34];
    float unk_34;                   /* 0x34 */
    char pad_38[4];
    float unk_3C;                   /* 0x3C */
    float unk_40;                   /* 0x40 */
    unsigned int unk_44;            /* 0x44 */
    char pad_48[4];
    Moby *firePos;                  /* 0x4C */
    unsigned char useNavMesh;       /* 0x50 */
    unsigned char unk_51;           /* 0x51 */
    char pad_52[2];
    void *suspender;                /* 0x54 */
    Curve *path;                    /* 0x58 */
    MobyLink waveLink;              /* 0x5C */
} Navigate;

typedef struct Quat { float x, y, z, w; } Quat;

typedef struct ANIM_Manipulator {
    char pad_00[0x14];
    Quat rotation;                  /* 0x14 */
    VEC3 scale;                     /* 0x24 */
    char pad_30[4];
} ANIM_Manipulator;

typedef struct FireProjectileParams {
    int unk_00;                     /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    unsigned char unk_10;           /* 0x10 */
    unsigned char unk_11;           /* 0x11 */
    unsigned char unk_12;           /* 0x12 */
    unsigned char unk_13;           /* 0x13 */
    int unk_14;                     /* 0x14 */
    unsigned char unk_18;           /* 0x18 */
} FireProjectileParams;

typedef struct AttackData {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    int unk_08;                     /* 0x08 */
    float unk_0C;                   /* 0x0C */
    const ConfigData *config;       /* 0x10 */
} AttackData;

typedef struct Amoeboid_Path {
    State base;                     /* 0x00 */
    char pad_0C[0x14];
} Amoeboid_Path;

typedef struct Amoeboid_Bite {
    State base;                     /* 0x00 */
    int unk_0C;                     /* 0x0C */
    const ConfigData *config;       /* 0x10 */
    State *next;                    /* 0x14 */
    int unk_18;                     /* 0x18 */
} Amoeboid_Bite;

typedef struct Amoeboid_Suspended {
    State base;                     /* 0x00 */
    char pad_0C[0x4];
} Amoeboid_Suspended;

typedef struct FireProjectileWithTurn {
    State base;                     /* 0x00 */
    char pad_0C[0x18];
} FireProjectileWithTurn;

typedef struct ControlledMoveToFirePos {
    State base;                     /* 0x00 */
    char pad_0C[0x10];
} ControlledMoveToFirePos;

typedef struct AttackState {
    State base;                     /* 0x00 */
    Navigate *navigate;             /* 0x0C */
    AttackData *data;               /* 0x10 */
    int unk_14;                     /* 0x14 */
    int unk_18;                     /* 0x18 */
    int unk_1C;                     /* 0x1C */
    int unk_20;                     /* 0x20 */
} AttackState;

typedef struct MoveState {
    State base;                     /* 0x00 */
    Navigate *navigate;             /* 0x0C */
    const ConfigData *config;       /* 0x10 */
} MoveState;

typedef struct Amoeboid_Suspicious {
    State base;                     /* 0x00 */
    char pad_0C[0x8];
} Amoeboid_Suspicious;

typedef struct BasicGetHit {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} BasicGetHit;

typedef struct BasicDeath {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} BasicDeath;

typedef struct AmoeboidStates {
    StateMachine machine;           /* 0x000 */
    PlayAnimTurn turn;              /* 0x014 */
    Amoeboid_Path path;             /* 0x024 */
    PlayAnimTurn turn2;             /* 0x044 */
    Amoeboid_Bite bite;             /* 0x054 */
    Amoeboid_Suspended suspended;   /* 0x070 */
    FireProjectileWithTurn fire;    /* 0x080 */
    ControlledMoveToFirePos moveToFirePos;  /* 0x0A4 */
    AttackState attack;             /* 0x0C0 */
    MoveState move;                 /* 0x0E4 */
    Amoeboid_Suspicious suspicious; /* 0x0F8 */
    BasicDeath death;               /* 0x10C */
    BasicGetHit getHit;             /* 0x124 */
    BasicGetHit getHitHard;         /* 0x13C */
    TangleVineTrap tangleVineTrap;  /* 0x154 */
    Hypnotized hypnotized;          /* 0x168 */
    KnucklesKnockback knucklesKnockback;    /* 0x180 */
} AmoeboidStates;

typedef struct AmoeboidContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x1C];
    unsigned int firePosSlot;       /* 0x03C */
    HypnotizedData hypnotizedData;  /* 0x040 */
    NavMeshUserData navData;        /* 0x054 */
    FireProjectileParams fireParams;    /* 0x058 */
    AttackData attackData;          /* 0x074 */
    char pad_088[8];
    unsigned char offPath;          /* 0x090 */
    char pad_091[3];
    ANIM_Manipulator manipulator;   /* 0x094 */
    AmoeboidStates states;          /* 0x0C8 */
    int effects;                    /* 0x284 */
    int unk_288;                    /* 0x288 */
    int unk_28C;                    /* 0x28C */
    char transientData[4];          /* 0x290 */
} AmoeboidContent;

extern const char _vt$15AmoeboidContent[];
extern const ConfigData D_L16_002B6F70;
extern const ConfigData D_L16_002B6FA0;
extern const ConfigData D_L16_002B6FB0;
extern const ConfigData D_L16_002B6FC8;
extern const ConfigData D_L16_002B6FE0;
extern const ConfigData D_L16_002B6FF8;
extern const ConfigData D_L16_002B7010;
extern const ConfigData D_L16_002B7070;
extern const ConfigData D_L16_002B7098;
extern const ConfigData D_L16_002B70A8;
extern const ConfigData D_L16_002B70B0;
extern const ConfigData D_L16_002B70F0;
extern const ConfigData D_L16_002B7118;
extern const ConfigData D_L16_002B7150;
extern const ConfigData D_L16_003B74D0;
extern const ConfigData D_L16_003B7500;
extern TransientSize D_L16_00275C04;
extern int G_levelId;
extern VEC3 g_zeroVec3;

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int hash, unsigned int level, int replay);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby,
                                                                      int type, void *data);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void Init__12PlayAnimTurnPC18PlayAnimTurnConfig(PlayAnimTurn *self, const ConfigData *config);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(TangleVineTrap *self,
                                                                  const ConfigData *config,
                                                                  State *next);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(
    KnucklesKnockback *self, const ConfigData *config, Navigate *navigate);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*callback)(Moby *));
extern AmoeboidStates *func_L16_0BA6C0(AmoeboidStates *self);
extern void Amoeboid_PostAnimCallback__FP4Moby(Moby *moby);
extern void Amoeboid_Spawn__FP4Moby(Moby *moby);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator,
                                                           unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(MobyAnim *mixer,
                                                                   ANIM_Manipulator *manipulator);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void Init__18Amoeboid_SuspendedPC23AmoeboidSuspendedConfig(Amoeboid_Suspended *self,
                                                                  const ConfigData *config);
extern void Init__13Amoeboid_PathP5CurvePC16PathFollowParams(Amoeboid_Path *self, Curve *curve,
                                                             const ConfigData *params);
extern void Init__10BasicDeathPC17BasicGetHitConfig(BasicDeath *self, const ConfigData *config);
extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(BasicGetHit *self,
                                                            const ConfigData *config, State *next);
extern void Init__19Amoeboid_SuspiciousPC24AmoeboidSuspiciousConfigP8Navigate(
    Amoeboid_Suspicious *self, const ConfigData *config, Navigate *navigate);
extern void Init__23ControlledMoveToFirePosPC29ControlledMoveToFirePosConfigP8NavigateP4MobyPUi(
    ControlledMoveToFirePos *self, const ConfigData *config, Navigate *navigate, Moby *firePos,
    unsigned int *slot);
extern void Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
    FireProjectileWithTurn *self, const ConfigData *config, const FireProjectileParams *params,
    int turn);

static __inline__ unsigned char HasPath(const Navigate *self)
{
    return self->path != 0;
}

static __inline__ void SetQuat(Quat *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Constructs the content in the memory the moby already owns. */
static __inline__ void ConstructContent(AmoeboidContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$15AmoeboidContent;
        SetQuat(&self->manipulator.rotation, 0.0f, 0.0f, 0.0f, 1.0f);
        func_L16_0BA6C0(&self->states);
        self->effects = 0;
    }
}

static __inline__ void CopyGroundVector(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void InitHypnotizedData(HypnotizedData *self, const VEC3 *dir)
{
    self->unk_10 = 0;
    CopyGroundVector(&self->dir, dir);
    self->unk_00 = 0.0f;
    self->unk_04 = 0.0f;
}

static __inline__ void InitTransient(WorldGridTransientLink *link, Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void SetMoby(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

static __inline__ void InitHypnotized(Hypnotized *self, const ConfigData *config,
                                      HypnotizedData *data, State *next)
{
    self->config = config;
    self->data = data;
    self->next = next;
}

/* Joins the linked wave while it has room; without a wave the enemy spawns now. */
static __inline__ void JoinWave(MobyLink *link, Moby *moby, void (*spawn)(Moby *))
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        if (((EnemyWaveState *)link->moby->state)->count < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(link->moby, moby, spawn);
    } else if (spawn != 0) {
        spawn(moby);
    }
}

static __inline__ void InitBite(Amoeboid_Bite *self, const ConfigData *config, State *next)
{
    self->config = config;
    self->unk_18 = 0;
    self->next = next;
}

static __inline__ void InitAttack(AttackState *self, AttackData *data, Navigate *navigate)
{
    self->data = data;
    self->navigate = navigate;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
}

static __inline__ void InitMove(MoveState *self, const ConfigData *config, Navigate *navigate)
{
    self->config = config;
    self->navigate = navigate;
}

int Amoeboid_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = self->params;
    AmoeboidContent *content = self->state;

    ConstructContent(content);

    if (navigate->unk_44 >= 13)
        return 0;

    self->flags |= 0x1000;
    self->unk_7A = 1;
    self->anim->postAnimCallback = Amoeboid_PostAnimCallback__FP4Moby;
    self->updateDistance = self->drawDistance = 30;

    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&content->manipulator, 0, 4);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->anim, &content->manipulator);
    SetVec3(&content->manipulator.scale, 0.85f, 0.85f, 0.85f);

    if (navigate->unk_51)
        self->unk_47 = 1;

    content->health = ENEMYSTATS_GetHealth__FUiUib(0xD1054DAD, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());

    if (navigate->useNavMesh && !HasPath(navigate)) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->pos);
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 1,
                                                                   &content->navData);
    } else {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 0, 0);
    }

    InitHypnotizedData(&content->hypnotizedData, &g_zeroVec3);
    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1);
    InitTransient(&content->link, self);
    content->firePosSlot = 0xFF;

    Add__12StateMachineP5State(&content->states.machine, &content->states.death.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHitHard.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.tangleVineTrap.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.hypnotized.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.knucklesKnockback.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.turn.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.suspicious.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.moveToFirePos.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.fire.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.turn2.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.attack.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.move.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.bite.base);
    if (navigate->suspender != 0) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.suspended.base);
        Init__18Amoeboid_SuspendedPC23AmoeboidSuspendedConfig(&content->states.suspended,
                                                              &D_L16_002B70F0);
    }
    if (HasPath(navigate)) {
        content->offPath = 0;
        Add__12StateMachineP5State(&content->states.machine, &content->states.path.base);
        Init__13Amoeboid_PathP5CurvePC16PathFollowParams(&content->states.path, navigate->path,
                                                         &D_L16_002B6FA0);
    } else {
        content->offPath = 1;
    }

    content->attackData.unk_00 = 1;
    content->attackData.unk_04 = 0;
    content->attackData.unk_08 = 0;
    content->attackData.unk_0C = navigate->unk_40;
    content->attackData.config = &D_L16_002B6F70;
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.turn, &D_L16_002B6FF8);
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.turn2, &D_L16_003B74D0);
    InitBite(&content->states.bite, &D_L16_002B7070, &content->states.move.base);
    InitAttack(&content->states.attack, &content->attackData, navigate);
    InitMove(&content->states.move, &D_L16_002B7098, navigate);
    Init__10BasicDeathPC17BasicGetHitConfig(&content->states.death, &D_L16_002B6FE0);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->states.getHit, &D_L16_002B6FB0, 0);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->states.getHitHard, &D_L16_002B6FC8, 0);
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(
        &content->states.tangleVineTrap, &D_L16_002B70A8, &content->states.getHit.base);
    InitHypnotized(&content->states.hypnotized, &D_L16_002B7118, &content->hypnotizedData, 0);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(
        &content->states.knucklesKnockback, &D_L16_002B7150, navigate);
    Init__19Amoeboid_SuspiciousPC24AmoeboidSuspiciousConfigP8Navigate(&content->states.suspicious,
                                                                      &D_L16_002B70B0, navigate);
    Init__23ControlledMoveToFirePosPC29ControlledMoveToFirePosConfigP8NavigateP4MobyPUi(
        &content->states.moveToFirePos, &D_L16_003B7500, navigate, navigate->firePos,
        &content->firePosSlot);

    content->fireParams.unk_00 = 0;
    content->fireParams.unk_04 = navigate->unk_34;
    content->fireParams.unk_08 = navigate->unk_3C;
    content->fireParams.unk_0C = navigate->unk_40;
    content->fireParams.unk_10 = 1;
    content->fireParams.unk_11 = 1;
    content->fireParams.unk_12 = 1;
    content->fireParams.unk_13 = 0;
    content->fireParams.unk_18 = 0;
    content->fireParams.unk_14 = 0;
    Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
        &content->states.fire, &D_L16_002B7010, &content->fireParams, 1);

    SetMoby(&content->states.machine, self);
    Setup__12StateMachinePvi(&content->states.machine, content->transientData,
                             D_L16_00275C04.value);

    content->effects = 0;
    content->unk_28C = 200;
    content->unk_288 = 30;
    JoinWave(&navigate->waveLink, self, Amoeboid_Spawn__FP4Moby);

    self->groupMask = 0xFFFE;
    self->object->groupMask = 0xFFFF0001;
    return 1;
}
