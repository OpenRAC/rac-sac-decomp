/* SentryTurret02_Init__FP4Moby -- 888 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a sentry turret: its joint manipulators, its state machine, its entry in the
 * dynamic world grid, its health and its place in an enemy wave.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HenchbotA_Init__FP4Moby.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct AnimMixer {
    char pad_00[0xB0];
    void (*animCallback)(Moby *moby);         /* 0xB0 */
    void (*modifyJointsCallback)(Moby *moby); /* 0xB4 */
} AnimMixer;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                    /* 0x0C */
    int blocksPlayer;                 /* 0x10 */
    int blocksCamera;                 /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                  /* 0x04 */
    char pad_08[0x43];
    unsigned char category;           /* 0x4B */
} MobyType;

typedef struct TurretParams {
    int trigger;                      /* 0x00 */
    Moby *wave;                       /* 0x04 */
} TurretParams;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                   /* 0x40 */
    unsigned char form;               /* 0x44 */
    char pad_45[3];
    AnimMixer *mixer;                 /* 0x48 */
    char pad_4C[8];
    TurretParams *params;             /* 0x54 */
    struct SentryTurret02Content *content; /* 0x58 */
    char pad_5C[8];
    int flags;                        /* 0x64 */
    char pad_68[4];
    unsigned int color;               /* 0x6C */
    int unk_70;                       /* 0x70 */
};

/* A moby's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;             /* 0x00 */
    unsigned char kind;               /* 0x02 */
    unsigned char grid;               /* 0x03 */
    const Moby *owner;                /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid { char pad_00[0x68]; } WorldGrid;

typedef struct State { char pad_00[0xC]; } State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* 0x10 */
} StateMachine;

typedef struct BasicActivatedIdle { State base; char pad_0C[8]; } BasicActivatedIdle;
typedef struct BasicFireProjectile { State base; char pad_0C[8]; } BasicFireProjectile;
typedef struct SentryTurret02Wait { State base; char pad_0C[0xC]; } SentryTurret02Wait;
typedef struct BasicPlayAnim { State base; char pad_0C[8]; } BasicPlayAnim;

typedef struct ANIM_Manipulator {
    char pad_00[0x14];
    VEC4 rotation;                    /* 0x14 */
    char pad_24[0x10];
} ANIM_Manipulator;

typedef struct SentryTurret02Content {
    float health;                     /* 0x00 */
    const void *vtable;               /* 0x04 */
    WorldGridIntersectResult link;    /* 0x08 */
    StateMachine machine;             /* 0x10 */
    BasicActivatedIdle idle;          /* 0x24 */
    BasicFireProjectile fire;         /* 0x38 */
    SentryTurret02Wait wait;          /* 0x4C */
    BasicPlayAnim open;               /* 0x64 */
    State aim;                        /* 0x78 */
    ANIM_Manipulator yaw;             /* 0x84 */
    ANIM_Manipulator pitch;           /* 0xB8 */
    int unk_EC;                       /* 0xEC */
    int unk_F0;                       /* 0xF0 */
    unsigned char unk_F4;             /* 0xF4 */
    int unk_F8;                       /* 0xF8 */
    char transient[4];                /* 0xFC */
} SentryTurret02Content;

/* Shared size of the transient state data. */
typedef struct TransientSize {
    int size;
} TransientSize;

extern const VEC3 g_zeroVec3;
extern int G_levelId;
extern WorldGrid G_dynaGrid[];
extern TransientSize D_L04_0028AC3C;
extern const char D_L04_002CE670[];
extern const char D_L04_002CE688[];
extern const char D_L04_002CE6A0[];
extern const char g_st02_idle_config[];
extern SentryTurret02Content *__21SentryTurret02Content(SentryTurret02Content *self);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator, unsigned int joint, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(AnimMixer *mixer, ANIM_Manipulator *manipulator);
extern void Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(BasicPlayAnim *self, const void *config, State *next);
extern void Init__18SentryTurret02WaitPC19BasicPlayAnimConfigP5StateT2(SentryTurret02Wait *self, const void *config, State *next, State *other);
extern void Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(BasicFireProjectile *self, const void *config, State *next);
extern void Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(BasicActivatedIdle *self, const void *config, State *next);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, int attributes);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern void SentryTurret02_Activate__FP4Moby(Moby *moby);
extern void SentryTurret02_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void SentryTurret02_AnimCallback__FP4Moby(Moby *moby);

static __inline__ SentryTurret02Content *Construct(SentryTurret02Content *content)
{
    if (content != 0)
        __21SentryTurret02Content(content);
    return content;
}

static __inline__ void SetVec4(VEC4 *out, const VEC3 *v, float w)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = w;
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
    return GetFormAttributes(moby, ((unsigned int)moby->flags >> 3) & 1);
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

static __inline__ void InsertLink(WorldGridIntersectResult *link, const VEC3 *min,
                                  const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitLink(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->index = 0xFFFF;
}

static __inline__ void AddLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int SentryTurret02_Init__FP4Moby(Moby *self)
{
    TurretParams *params = self->params;
    SentryTurret02Content *content = self->content;
    StateMachine *machine;

    Construct(content);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&content->yaw, 9, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &content->yaw);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&content->pitch, 15, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &content->pitch);
    SetVec4(&content->yaw.rotation, &g_zeroVec3, 1.0f);
    SetVec4(&content->pitch.rotation, &g_zeroVec3, 1.0f);
    content->unk_F0 = 0;
    content->unk_EC = 0;
    content->unk_F4 = 0;

    machine = &content->machine;
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(&content->open, D_L04_002CE6A0, &content->idle.base);
    Add__12StateMachineP5State(machine, &content->open.base);
    Init__18SentryTurret02WaitPC19BasicPlayAnimConfigP5StateT2(&content->wait, D_L04_002CE688, &content->open.base, &content->aim);
    Add__12StateMachineP5State(machine, &content->wait.base);
    Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(&content->fire, D_L04_002CE670, &content->aim);
    Add__12StateMachineP5State(machine, &content->fire.base);
    Add__12StateMachineP5State(machine, &content->aim);
    Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(&content->idle, g_st02_idle_config, &content->aim);
    Add__12StateMachineP5State(machine, &content->idle.base);
    machine->moby = self;
    Setup__12StateMachinePvi(machine, content->transient, D_L04_0028AC3C.size);
    content->unk_F8 = 0;

    self->flags |= 0x4000;
    InitLink(&content->link, self);
    AddLink(&content->link, GetCollisionAttributes(self) | 0x1018);

    content->health = ENEMYSTATS_GetHealth__FUiUib(0x2BAC9942, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());
    if (params->wave != 0) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave, self, SentryTurret02_Activate__FP4Moby);
        self->flags &= ~0x20;
        self->flags &= ~0x10;
    }
    self->mixer->modifyJointsCallback = SentryTurret02_ModifyJointsCallback__FP4Moby;
    self->mixer->animCallback = SentryTurret02_AnimCallback__FP4Moby;
    self->color = 0xFFD9D9D9;
    self->unk_70 = 0;
    return 1;
}
