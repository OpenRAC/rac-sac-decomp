/* GiantClankPlayer_Init__FP4Moby -- 1112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the giant Clank player: constructs the player on the first run, enters it in the dynamic
 * world grid, gives it its states, and fits its size to the level. The retail code also stores the
 * old and the doubled scale of the object in temporaries that it never reads.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

/* Every component of a times a float: one register holds the float, then the result. */
static __inline__ vfreg EeVuMulFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

/* Vector, matrix and object types, and the change of the scale of an object. */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef union PVec3 {
    u128 q;
    VEC3 v;
} PVec3;

typedef struct PMtx {
    PVec3 row[4];                   /* 0x00 */
} PMtx;

typedef struct Color { unsigned char r, g, b, a; } Color;

typedef struct ApeDef {
    char pad_00[0x60];
    int kind;                       /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    PMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    PVec3 scale;                    /* 0x90 */
    unsigned long flags : 34;       /* 0xA0 */
    unsigned long hasScale : 1;
    unsigned long moreFlags : 6;
    unsigned long opacity : 8;
    unsigned long lastFlags : 15;
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    int lightMask;                  /* 0x118 */
    char pad_11C[0x14];
    Color tint;                     /* 0x130 */
} ApeObj;

extern const PVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *self);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const PVec3 *a, const PVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetScale(ApeObj *self, const PVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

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

typedef struct MobyLink MobyLink;
typedef struct ANIM_Mixer ANIM_Mixer;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    ANIM_Mixer *anim;               /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    MobyLink *params;               /* 0x54 */
    struct GiantClankState *state;  /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct WorldGridTransientLink {
    char pad_00[0xE];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct ConfigData {
    int unk_00;                     /* 0x00 */
} ConfigData;

typedef struct State {
    int unk_00[3];                  /* 0x00 */
    const ConfigData *config;       /* 0x0C */
} State;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef struct GiantClankPlayer GiantClankPlayer;

typedef struct StateMachine {
    char pad_00[0x10];
    GiantClankPlayer *owner;        /* 0x10 */
} StateMachine;

typedef struct ANIM_Manipulator {
    char pad_00[0x34];
} ANIM_Manipulator;

struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x1F8];
    ANIM_Manipulator manipulator;   /* 0x45C */
    char pad_490[0x604];
    WorldGridTransientLink link;    /* 0xA94 */
    char pad_AA8[0x34];
    float energy;                   /* 0xADC */
    int unk_AE0;                    /* 0xAE0 */
    char pad_AE4[4];
    float scale;                    /* 0xAE8 */
    char pad_AEC[3];
    unsigned char unk_AEF;          /* 0xAEF */
    char pad_AF0[0xD8];
    StateMachine machine;           /* 0xBC8 */
    char state0[0xC];               /* 0xBDC */
    State state1;                   /* 0xBE8 */
    State state2;                   /* 0xBF8 */
    State state3;                   /* 0xC08 */
    char state4[0xC];               /* 0xC18 */
    int unk_C24;                    /* 0xC24 */
    int unk_C28;                    /* 0xC28 */
    SoundHandle sound;              /* 0xC2C */
};

typedef struct GiantClankState {
    GiantClankPlayer *player;       /* 0x000 */
    GiantClankPlayer clank;         /* 0x004 */
    char pad_C34[0xF0];
    char transientData[4];          /* 0xD24 */
} GiantClankState;

typedef struct TransientSize {
    int value;                      /* 0x00 */
} TransientSize;

typedef struct PLR_VTABLE PLR_VTABLE;
extern unsigned char g_moby_firstInit;
extern WorldGrid G_dynaGrid[];
extern SoundHandle G_invalidSoundHandle;
extern int G_levelId;
extern const PLR_VTABLE D_L05_002385B8;
extern const ConfigData D_L05_00238570;
extern const ConfigData D_L05_002385A0;
extern const ConfigData D_L05_00238580;
extern TransientSize D_L05_002032D8;
extern void *__6PLAYER(void *self);
extern void *func_L05_0C83F8(void *self);
extern void GCP_ClearHitMoby__FP16GiantClankPlayer(GiantClankPlayer *self);
extern void PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(GiantClankPlayer *self, const PLR_VTABLE *vtable, Moby *moby);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

extern void GCP_Show__FP6PLAYERb(GiantClankPlayer *self, int show);
extern void PLAYER_ActivateIfContinePoint__FP6PLAYER(GiantClankPlayer *self);

extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator, unsigned int bone,
                                                           unsigned int mode);

extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer, ANIM_Manipulator *manipulator);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void Add__12StateMachineP5State(StateMachine *self, void *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void GiantQwarkBlaster_ScaleEffect__Ff(float scale);
extern void SECANIM_InitRightArmSecAnim__FP6PLAYERUi(GiantClankPlayer *self, unsigned int mode);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

static __inline__ void ConstructClank(GiantClankPlayer *self)
{
    if (self != 0) {
        __6PLAYER(self);
        func_L05_0C83F8(&self->machine);
    }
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

static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ void SetConfig(State *state, const ConfigData *config)
{
    state->config = config;
}

static __inline__ void SetOwner(StateMachine *self, GiantClankPlayer *owner)
{
    self->owner = owner;
}

static __inline__ void InitStates(GiantClankPlayer *self)
{
    SetOwner(&self->machine, self);
    Add__12StateMachineP5State(&self->machine, self->state4);
    Add__12StateMachineP5State(&self->machine, self->state0);
    Add__12StateMachineP5State(&self->machine, &self->state1);
    Add__12StateMachineP5State(&self->machine, &self->state3);
    Add__12StateMachineP5State(&self->machine, &self->state2);
    SetConfig(&self->state1, &D_L05_00238570);
    SetConfig(&self->state2, &D_L05_002385A0);
    SetConfig(&self->state3, &D_L05_00238580);
}

static __inline__ void MulEach(PVec3 *self, float s)
{
    PVec3 result;

    EeVuStore(&result, EeVuMulFloat(EeVuLoad(self), s));
    EeVuStore(self, EeVuLoad(&result));
}

int GiantClankPlayer_Init__FP4Moby(Moby *moby)
{
    GiantClankState *state = moby->state;
    GiantClankPlayer *player;

    if (g_moby_firstInit)
        ConstructClank(&state->clank);
    player = &state->clank;
    state->player = player;
    player->moby = moby;
    moby->flags |= 0x20;
    player->energy = 100.0f;
    player->unk_AE0 = 0;
    GCP_ClearHitMoby__FP16GiantClankPlayer(player);
    moby->flags |= 0x40000;
    player->unk_AEF = 0;
    PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(player, &D_L05_002385B8, moby);
    AddTransient(&player->link, GetCollisionAttributes(moby) | 0x50);
    player->moby = moby;
    GCP_Show__FP6PLAYERb(player, 0);
    PLAYER_ActivateIfContinePoint__FP6PLAYER(player);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&player->manipulator, 0x2E, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(player->moby->anim, &player->manipulator);
    player->sound = G_invalidSoundHandle;
    player->unk_C24 = 0;
    player->unk_C28 = 0;
    MOBY_InitMobyLink__FP8MobyLinkb(player->moby->params, 0);
    if (g_moby_firstInit) {
        InitStates(player);
        Setup__12StateMachinePvi(&player->machine, state->transientData, D_L05_002032D8.value);
        player->scale = G_levelId == 27 ? 0.5f : 1.0f;
        GiantQwarkBlaster_ScaleEffect__Ff(player->scale);
    }
    SECANIM_InitRightArmSecAnim__FP6PLAYERUi(player, 0x34);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &player->moby->matrix, player->scale, player->scale, player->scale);
    if (G_levelId != 27) {
        if (player->moby->object != 0) {
            PVec3 scale;

            scale.q = player->moby->object->scale.q;
            MulEach(&scale, 2.0f);
            SetScale(player->moby->object, &scale);
        }
    } else {
        moby->flags |= 0x2000000;
    }
    return 1;
}
