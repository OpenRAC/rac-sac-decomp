/* AmoeboidSmall_Init__FP4Moby -- 1416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a small amoeboid: constructs its content, registers the states of its
 * state machine with their configurations, shrinks the model and joins the wave
 * of the moby it is linked to. As in the retail code, the effects field is cleared
 * twice: when the content is constructed and again at the end of the setup.
 */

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

struct Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct ApeObj {
    char pad_00[0x118];
    unsigned int groupMask;         /* 0x118 */
} ApeObj;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[6];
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

typedef struct Curve Curve;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct Navigate {
    char pad_00[0x3C];
    int enabled;                    /* 0x3C */
    char pad_40[4];
    unsigned char useNavMesh;       /* 0x44 */
    unsigned char isKamikaze;       /* 0x45 */
    char pad_46[2];
    void *suspender;                /* 0x48 */
    Curve *path;                    /* 0x4C */
    char pad_50[8];
    MobyLink waveLink;              /* 0x58 */
} Navigate;

/* The part of the wave moby's state that is used here. */
typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count;            /* 0x68 */
} EnemyWaveState;

typedef struct NavMeshUserData {
    char pad_00[3];
} NavMeshUserData;

typedef struct Quat {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} Quat;

typedef struct ANIM_Manipulator {
    char pad_00[0x14];
    Quat rotation;                  /* 0x14 */
    VEC3 scale;                     /* 0x24 */
    char pad_30[4];
} ANIM_Manipulator;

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

typedef struct AmoeboidSmall_Path {
    State base;                     /* 0x00 */
    char pad_0C[0x14];
} AmoeboidSmall_Path;

typedef struct AmoeboidSmall_MoveToAttackPos {
    State base;                     /* 0x00 */
    char pad_0C[0x10];
} AmoeboidSmall_MoveToAttackPos;

typedef struct AmoeboidSmall_Kamikaze {
    State base;                     /* 0x00 */
    Navigate *navigate;             /* 0x0C */
    const ConfigData *config;       /* 0x10 */
    int unk_14;                     /* 0x14 */
    int unk_18;                     /* 0x18 */
    int unk_1C;                     /* 0x1C */
    int unk_20;                     /* 0x20 */
} AmoeboidSmall_Kamikaze;

typedef struct AmoeboidSmall_Suspended {
    State base;                     /* 0x00 */
    char pad_0C[4];
} AmoeboidSmall_Suspended;

typedef struct AmoeboidSmall_Melee {
    State base;                     /* 0x00 */
    int unk_0C;                     /* 0x0C */
    const ConfigData *config;       /* 0x10 */
    State *next;                    /* 0x14 */
    int unk_18;                     /* 0x18 */
} AmoeboidSmall_Melee;

typedef struct AmoeboidSmall_Suspicious {
    State base;                     /* 0x00 */
    char pad_0C[8];
} AmoeboidSmall_Suspicious;

typedef struct BasicGetHit {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} BasicGetHit;

typedef struct TangleVineTrap {
    State base;                     /* 0x00 */
    char pad_0C[8];
} TangleVineTrap;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float z;                        /* 0x04 */
} VEC2;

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

typedef struct AmoeboidSmallStates {
    StateMachine machine;           /* 0x000 */
    PlayAnimTurn playAnimTurn;      /* 0x014 */
    AmoeboidSmall_Path path;        /* 0x024 */
    AmoeboidSmall_MoveToAttackPos moveToAttackPos;  /* 0x044 */
    AmoeboidSmall_Kamikaze kamikaze;    /* 0x060 */
    AmoeboidSmall_Suspended suspended;  /* 0x084 */
    AmoeboidSmall_Melee melee;      /* 0x094 */
    State spewed;                   /* 0x0B0 */
    State budded;                   /* 0x0BC */
    AmoeboidSmall_Suspicious suspicious;    /* 0x0C8 */
    BasicGetHit death;              /* 0x0DC */
    BasicGetHit getHit;             /* 0x0F4 */
    BasicGetHit getHitHard;         /* 0x10C */
    TangleVineTrap tangleVineTrap;  /* 0x124 */
    Hypnotized hypnotized;          /* 0x138 */
    KnucklesKnockback knucklesKnockback;    /* 0x150 */
} AmoeboidSmallStates;

typedef struct AmoeboidSmallContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    char pad_008[0x34];
    int unk_3C;                     /* 0x03C */
    HypnotizedData hypnotizedData;  /* 0x040 */
    NavMeshUserData navData;        /* 0x054 */
    unsigned char unk_57;           /* 0x057 */
    unsigned char unk_58;           /* 0x058 */
    char pad_059[7];
    int unk_60;                     /* 0x060 */
    unsigned char offPath;          /* 0x064 */
    char pad_065[3];
    ANIM_Manipulator manipulator;   /* 0x068 */
    AmoeboidSmallStates states;     /* 0x09C */
    int unk_228;                    /* 0x228 */
    int effects;                    /* 0x22C */
    char transientData[4];          /* 0x230 */
} AmoeboidSmallContent;

/* Room a state machine of this enemy needs for the data of its current state. */
typedef struct TransientSize {
    int value;                      /* 0x00 */
} TransientSize;

extern const char _vt$20AmoeboidSmallContent[];
extern const ConfigData D_L16_002B72D0;
extern const ConfigData D_L16_002B72E0;
extern const ConfigData D_L16_002B7308;
extern const ConfigData D_L16_002B7320;
extern const ConfigData D_L16_002B7338;
extern const ConfigData D_L16_002B7350;
extern const ConfigData D_L16_002B7368;
extern const ConfigData D_L16_002B7370;
extern const ConfigData D_L16_002B7380;
extern const ConfigData D_L16_002B73A0;
extern const ConfigData D_L16_002B7428;
extern const ConfigData D_L16_002B7450;
extern TransientSize D_L16_00275C64;
extern int G_levelId;
extern VEC3 g_zeroVec3;

extern AmoeboidSmallStates *func_L16_0BED10(AmoeboidSmallStates *self);
extern void AmoeboidSmall_PostAnimCallback__FP4Moby(Moby *moby);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator,
                                                           unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(MobyAnim *mixer,
                                                                   ANIM_Manipulator *manipulator);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int hash, unsigned int level, int replay);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate,
                                                                       Moby *moby, int type,
                                                                       void *data);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Init__23AmoeboidSmall_SuspendedPC28AmoeboidSmallSuspendedConfig(
    AmoeboidSmall_Suspended *self, const ConfigData *config);
extern void Init__18AmoeboidSmall_PathP5CurvePC16PathFollowParams(AmoeboidSmall_Path *self,
                                                                  Curve *curve,
                                                                  const ConfigData *params);
extern void Init__12PlayAnimTurnPC18PlayAnimTurnConfig(PlayAnimTurn *self,
                                                       const ConfigData *config);
extern void Init__24AmoeboidSmall_SuspiciousPC29AmoeboidSmallSuspiciousConfigP8Navigate(
    AmoeboidSmall_Suspicious *self, const ConfigData *config, Navigate *navigate);
extern void Init__10BasicDeathPC17BasicGetHitConfig(BasicGetHit *self, const ConfigData *config);
extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(BasicGetHit *self,
                                                            const ConfigData *config,
                                                            State *next);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(TangleVineTrap *self,
                                                                  const ConfigData *config,
                                                                  State *next);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(
    KnucklesKnockback *self, const ConfigData *config, Navigate *navigate);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*callback)(Moby *));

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

static __inline__ void ScaleAxis(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Constructs the content in the memory the moby already owns. */
static __inline__ void ConstructContent(AmoeboidSmallContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$20AmoeboidSmallContent;
        SetQuat(&self->manipulator.rotation, 0.0f, 0.0f, 0.0f, 1.0f);
        func_L16_0BED10(&self->states);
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

static __inline__ void SetMoby(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

static __inline__ void InitKamikaze(AmoeboidSmall_Kamikaze *self, const ConfigData *config,
                                    Navigate *navigate)
{
    self->config = config;
    self->navigate = navigate;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
}

static __inline__ void InitMelee(AmoeboidSmall_Melee *self, const ConfigData *config, State *next)
{
    self->next = next;
    self->config = config;
    self->unk_18 = 0;
}

static __inline__ void InitHypnotized(Hypnotized *self, const ConfigData *config,
                                      HypnotizedData *data, State *next)
{
    self->config = config;
    self->data = data;
    self->next = next;
}

int AmoeboidSmall_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = self->params;
    AmoeboidSmallContent *content = self->state;

    ConstructContent(content);

    if (!navigate->enabled)
        return 1;

    self->flags |= 0x1000;
    self->unk_7A = 1;
    self->anim->postAnimCallback = AmoeboidSmall_PostAnimCallback__FP4Moby;
    self->updateDistance = self->drawDistance = 30;

    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&content->manipulator, 0, 4);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->anim, &content->manipulator);
    SetVec3(&content->manipulator.scale, 0.8f, 0.8f, 0.8f);

    if (navigate->isKamikaze)
        self->unk_47 = 1;

    content->health = ENEMYSTATS_GetHealth__FUiUib(0xFD30C5D1, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());

    if (navigate->useNavMesh && navigate->path == 0) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->pos);
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 1,
                                                                   &content->navData);
    } else {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 0, 0);
    }

    InitHypnotizedData(&content->hypnotizedData, &g_zeroVec3);
    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1);
    content->unk_58 = 0;
    content->unk_57 = 0;
    content->unk_3C = 0xFF;

    Add__12StateMachineP5State(&content->states.machine, &content->states.spewed);
    Add__12StateMachineP5State(&content->states.machine, &content->states.budded);
    Add__12StateMachineP5State(&content->states.machine, &content->states.death.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHit.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.getHitHard.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.tangleVineTrap.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.hypnotized.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.knucklesKnockback.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.playAnimTurn.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.suspicious.base);
    if (navigate->isKamikaze) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.kamikaze.base);
    } else {
        Add__12StateMachineP5State(&content->states.machine, &content->states.moveToAttackPos.base);
        Add__12StateMachineP5State(&content->states.machine, &content->states.melee.base);
    }
    if (navigate->suspender != 0) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.suspended.base);
        Init__23AmoeboidSmall_SuspendedPC28AmoeboidSmallSuspendedConfig(&content->states.suspended,
                                                                        &D_L16_002B73A0);
    }
    if (navigate->path != 0) {
        content->offPath = 0;
        Add__12StateMachineP5State(&content->states.machine, &content->states.path.base);
        Init__18AmoeboidSmall_PathP5CurvePC16PathFollowParams(&content->states.path, navigate->path,
                                                              &D_L16_002B72D0);
    } else {
        content->offPath = 1;
    }

    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(&content->states.playAnimTurn, &D_L16_002B7350);
    Init__24AmoeboidSmall_SuspiciousPC29AmoeboidSmallSuspiciousConfigP8Navigate(
        &content->states.suspicious, &D_L16_002B7370, navigate);
    if (navigate->isKamikaze)
        InitKamikaze(&content->states.kamikaze, &D_L16_002B7380, navigate);
    else
        InitMelee(&content->states.melee, &D_L16_002B72E0, &content->states.moveToAttackPos.base);
    Init__10BasicDeathPC17BasicGetHitConfig(&content->states.death, &D_L16_002B7338);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->states.getHit, &D_L16_002B7308, 0);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->states.getHitHard, &D_L16_002B7320, 0);
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(
        &content->states.tangleVineTrap, &D_L16_002B7368, &content->states.getHit.base);
    InitHypnotized(&content->states.hypnotized, &D_L16_002B7428, &content->hypnotizedData, 0);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(&content->states.knucklesKnockback,
                                                                   &D_L16_002B7450, navigate);

    SetMoby(&content->states.machine, self);
    Setup__12StateMachinePvi(&content->states.machine, content->transientData,
                                D_L16_00275C64.value);

    content->unk_60 = 1;
    content->unk_228 = 0;
    content->effects = 0;
    self->phase = 0;
    ScaleAxis(&self->right, 0.8f);
    ScaleAxis(&self->forward, 0.8f);
    ScaleAxis(&self->up, 0.8f);

    if (MOBY_InitMobyLink__FP8MobyLinkb(&navigate->waveLink, 0)
        && ((EnemyWaveState *)navigate->waveLink.moby->state)->count < 12)
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(navigate->waveLink.moby, self, 0);

    self->groupMask = 0xFFFE;
    self->object->groupMask = 0xFFFF0001;
    return 1;
}
