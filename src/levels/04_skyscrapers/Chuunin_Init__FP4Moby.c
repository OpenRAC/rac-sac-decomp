/* Chuunin_Init__FP4Moby -- 1488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a chuunin up: enters it in the world grid and in its enemy wave, builds
 * its state machine and starts the state that suits the way it was spawned.
 * The spawn callback is tested although it is never null here; the retail code
 * makes the same test.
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

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *self); /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    MobyAnim *anim;                 /* 0x48 */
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
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int navigateKind : 4;
    unsigned int unk_7A : 12;
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[8];
    unsigned short attributes;      /* 0x0C */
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

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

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


typedef struct StateMachine {
    char pad_00[0x10];
    Moby *owner;                    /* 0x10 */
} StateMachine;

/* One behaviour of an enemy. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtable;             /* 0x08 */
} State;

typedef struct ChuuninContent {
    float health;                   /* 0x000 */
    const void *vtable;             /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    StateMachine machine;           /* 0x020 */
    State idle;                  /* 0x034 */
    char pad_040[0x8];
    State reposition;            /* 0x048 */
    char pad_054[0x14];
    State attackAnim;            /* 0x068 */
    char pad_074[0x8];
    State shoot;                 /* 0x07C */
    char pad_088[0x8];
    State turnToTarget;          /* 0x090 */
    char pad_09C[0x8];
    State clone;                 /* 0x0A4 */
    char pad_0B0[0x10];
    State summonAnim;            /* 0x0C0 */
    char pad_0CC[0x8];
    State getHit;                /* 0x0D4 */
    char pad_0E0[0xC];
    State death;                 /* 0x0EC */
    char pad_0F8[0xC];
    State fireBreath;            /* 0x104 */
    State enter;                 /* 0x110 */
    State reset;                 /* 0x11C */
    State stealthAppear;         /* 0x128 */
    char pad_134[0x8];
    State vineTrap;              /* 0x13C */
    char pad_148[0x8];
    State cloneAnim;             /* 0x150 */
    char pad_15C[0x8];
    State knockback;             /* 0x164 */
    char pad_170[0x3C];
    VEC3 spawnPos;                  /* 0x1AC */
    char smoke[0x1C];               /* 0x1B8 */
    int unk_1D4;                    /* 0x1D4 */
    char transient[4];              /* 0x1D8 */
} ChuuninContent;

typedef struct Navigate {
    char pad_00[0x34];
} Navigate;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct ChuuninParams {
    Navigate navigate;              /* 0x00 */
    MobyLink wave;                  /* 0x34 */
} ChuuninParams;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char enemyCount;       /* 0x68 */
} EnemyWaveState;

typedef void (*SpawnCallback)(Moby *self);

/* Handle of a registered particle system. */
typedef struct ParticleSystem {
    int id;                         /* 0x00 */
} ParticleSystem;

extern int G_levelId;
extern ParticleSystem D_L04_00288EB0;
extern int D_L04_00288EB4;
extern const char D_L04_002CB5B8[];
extern const char D_L04_002CB5F8[];
extern const char D_L04_002CB610[];
extern const char D_L04_002CB628[];
extern const char D_L04_002CB640[];
extern const char D_L04_002CB650[];
extern const char D_L04_002CB668[];
extern const char D_L04_002CB680[];
extern const char D_L04_002CB698[];
extern const char D_L04_002CB6C0[];
extern const char D_L04_002CB6C8[];
extern const char D_L04_003CD2E8[];

extern ChuuninContent *__14ChuuninContent(ChuuninContent *self);
extern void Chuunin_PostAnimCallback__FP4Moby(Moby *self);
extern void Chuunin_SpawnInWave__FP4Moby(Moby *self);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, SpawnCallback spawn);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int classId, unsigned int level, int replay);
extern void NinjaSmokeSpiral_CreateGroup__FP21NinjaSmokeSpiralGroupPC22NinjaSmokeSpiralConfigiP4Moby(void *group, const void *config, int system, Moby *owner);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *transient, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *owner, int type, void *interface);
extern void Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(State *self, const void *config, State *next);
extern void Init__12ChuuninReset(State *self);
extern void Init__12ChuuninEnter(State *self);
extern void Init__10BasicDeathPC17BasicGetHitConfig(State *self, const void *config);
extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(State *self, const void *config, State *next);
extern void Init__12ChuuninCloneb(State *self, unsigned char isClone);
extern void Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(State *self, const void *config, State *next);
extern void Init__17BasicTurnToTargetPC23BasicTurnToTargetConfigP5State(State *self, const void *config, State *next);
extern void Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(State *self, const void *config, State *next);
extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(State *self, const void *config, Navigate *navigate, State *next, State *failed, int flags);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(State *self, const void *config, State *next);
extern void Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State(State *self, const void *config, Navigate *navigate, State *next);

static __inline__ void SetOwner(StateMachine *self, Moby *owner)
{
    self->owner = owner;
}

static __inline__ void Construct(ChuuninContent *content)
{
    if (content != 0)
        __14ChuuninContent(content);
}

/* Hands the enemy to its wave, or spawns it at once when it has none. */
static __inline__ void AddToWave(MobyLink *link, Moby *self, SpawnCallback spawn)
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        if (((EnemyWaveState *)link->moby->state)->enemyCount < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(link->moby, self, spawn);
    } else if (spawn != 0) {
        spawn(self);
    }
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void UpdateAttributes(WorldGridTransientLink *link, const Moby *moby)
{
    link->attributes = GetCollisionAttributes(moby) | 0x1010;
}

int Chuunin_Init__FP4Moby(Moby *self)
{
    ChuuninParams *params = self->params;
    ChuuninContent *state = self->state;

    Construct(state);
    self->anim->postAnim = Chuunin_PostAnimCallback__FP4Moby;
    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self) | 0x1010);
    AddToWave(&params->wave, self, Chuunin_SpawnInWave__FP4Moby);
    Copy(&state->spawnPos, (const VEC3 *)&self->matrix.row[3]);
    state->health = ENEMYSTATS_GetHealth__FUiUib(0xCD7FBFA1, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    NinjaSmokeSpiral_CreateGroup__FP21NinjaSmokeSpiralGroupPC22NinjaSmokeSpiralConfigiP4Moby(state->smoke, D_L04_002CB5B8, D_L04_00288EB0.id, self);
    SetOwner(&state->machine, self);
    Add__12StateMachineP5State(&state->machine, &state->stealthAppear);
    Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(&state->stealthAppear, D_L04_002CB698, &state->clone);
    Add__12StateMachineP5State(&state->machine, &state->reset);
    Init__12ChuuninReset(&state->reset);
    Add__12StateMachineP5State(&state->machine, &state->enter);
    Init__12ChuuninEnter(&state->enter);
    Add__12StateMachineP5State(&state->machine, &state->death);
    Init__10BasicDeathPC17BasicGetHitConfig(&state->death, D_L04_002CB680);
    Add__12StateMachineP5State(&state->machine, &state->fireBreath);
    Add__12StateMachineP5State(&state->machine, &state->getHit);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&state->getHit, D_L04_002CB668, &state->turnToTarget);
    Add__12StateMachineP5State(&state->machine, &state->clone);
    Init__12ChuuninCloneb(&state->clone, self->mode == 4);
    Add__12StateMachineP5State(&state->machine, &state->summonAnim);
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(&state->summonAnim, D_L04_002CB650, &state->turnToTarget);
    Add__12StateMachineP5State(&state->machine, &state->cloneAnim);
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(&state->cloneAnim, D_L04_002CB650, &state->clone);
    Add__12StateMachineP5State(&state->machine, &state->turnToTarget);
    Init__17BasicTurnToTargetPC23BasicTurnToTargetConfigP5State(&state->turnToTarget, D_L04_002CB640, &state->attackAnim);
    Add__12StateMachineP5State(&state->machine, &state->shoot);
    Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(&state->shoot, D_L04_002CB628, &state->reposition);
    Add__12StateMachineP5State(&state->machine, &state->attackAnim);
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(&state->attackAnim, D_L04_002CB610, &state->shoot);
    Add__12StateMachineP5State(&state->machine, &state->reposition);
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(&state->reposition, D_L04_003CD2E8, &params->navigate, &state->turnToTarget, 0, 0);
    Add__12StateMachineP5State(&state->machine, &state->idle);
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(&state->idle, D_L04_002CB5F8, &state->clone);
    Setup__12StateMachinePvi(&state->machine, state->transient, D_L04_00288EB4);
    Add__12StateMachineP5State(&state->machine, &state->vineTrap);
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(&state->vineTrap, D_L04_002CB6C0, &state->getHit);
    Add__12StateMachineP5State(&state->machine, &state->knockback);
    Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State(&state->knockback, D_L04_002CB6C8, &params->navigate, &state->death);
    state->unk_1D4 = 0;
    if (self->mode == 4) {
        SetActiveState__12StateMachineP5State(&state->machine, &state->summonAnim);
    } else {
        self->navigateKind = 2;
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 0, 0);
        if (self->mode == 1) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->enter);
        } else if (self->mode == 2) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->cloneAnim);
        } else if (self->mode == 3) {
            self->flags |= 0x400;
            SetActiveState__12StateMachineP5State(&state->machine, &state->stealthAppear);
        } else {
            SetActiveState__12StateMachineP5State(&state->machine, &state->idle);
        }
    }
    UpdateAttributes(&state->link, self);
    return 1;
}
