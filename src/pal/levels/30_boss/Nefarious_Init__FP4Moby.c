/* Nefarious_Init__FP4Moby -- 1020 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up Doctor Nefarious for the final fight: navigation, the state machine
 * with its states, health, the entry in the dynamic world grid, the textures
 * of the bombs and the model scale. As in the retail code, unk_8C is cleared twice:
 * by the constructor and again near the end.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Moby Moby;
typedef struct State State;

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

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                    /* 0x90 */
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
    char pad_A8[0x88];
    unsigned long long unk_130_0 : 49;  /* 0x130 */
    unsigned long long unk_130_49 : 1;
    unsigned long long unk_130_50 : 14;
} ApeObj;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} Sub;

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

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    Sub *sub;                       /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

/* The placed parameters begin with the navigation data. */
typedef struct Navigate {
    char pad_00[0x31];
    unsigned char field_31;         /* 0x31 */
    char pad_32[2];
    int field_34;                   /* 0x34 */
    char pad_38[0x10];
    int field_48;                   /* 0x48 */
} Navigate;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *owner;                    /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct PlainState {
    char pad_00[0xC];
} PlainState;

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

typedef struct NefariousStates {
    PlainState unk_00;              /* 0x00 */
    PlainState unk_0C;              /* 0x0C */
    PlainState unk_18;              /* 0x18 */
    PlainState unk_24;              /* 0x24 */
    StateMachine machine;           /* 0x30 */
    PlainState unk_44;              /* 0x44 */
} NefariousStates;

typedef struct NefariousData {
    float health;                   /* 0x00 */
    const void *vtable;             /* 0x04 */
    NefariousStates states;         /* 0x08 */
    int unk_58;                     /* 0x58 */
    int unk_5C;                     /* 0x5C */
    float upX;                      /* 0x60 */
    float upZ;                      /* 0x64 */
    WorldGridTransientLink link;    /* 0x68 */
    unsigned char unk_80;           /* 0x80 */
    unsigned char unk_81;           /* 0x81 */
    int unk_84;                     /* 0x84 */
    unsigned char unk_88;           /* 0x88 */
    signed char unk_89;             /* 0x89 */
    unsigned char unk_8A;           /* 0x8A */
    unsigned char unk_8B;           /* 0x8B */
    int unk_8C;                     /* 0x8C */
    int unk_90;                     /* 0x90 */
    char transient[4];              /* 0x94 */
} NefariousData;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* A draw material, named by its handle. */
typedef struct Material {
    unsigned int handle;            /* 0x00 */
} Material;

extern int G_levelId;
extern int D_L30_0025DE80;
extern int g_ParticleTextureHandles[];
extern Material g_BombAttackMat;
extern Material g_BombStaticMat;
extern const AVec3 _10AVec3Const$ONE;
extern const char _vt$12EnemyContent[];

extern NefariousStates *__Q216NefariousContent5State(NefariousStates *self);
extern void Nefarious_PostAnimCallback__FP4Moby(Moby *self);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby,
                                                                      int type, void *data);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Moby *moby, unsigned int anim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void Dirty__6ApeObj(ApeObj *object);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(NefariousData *content)
{
    if (content != 0) {
        content->vtable = _vt$12EnemyContent;
        __Q216NefariousContent5State(&content->states);
        content->unk_8C = 0;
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

static __inline__ void SetVec(AVec3 *a, float x, float y, float z)
{
    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

/* The bool a comparison builds up: a single byte. */
typedef struct Bool {
    unsigned char value;        /* 0x00 */
} Bool;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ int IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

int Nefarious_Init__FP4Moby(Moby *self)
{
    NefariousData *content = self->state;
    Navigate *navigate = self->params;
    StateMachine *machine;

    if (navigate->field_34 == 0 || navigate->field_48 == 0)
        return 0;
    if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 0, 0))
        return 0;
    navigate->field_31 = 3;
    Construct(content);

    machine = &content->states.machine;
    machine->moby = self;
    Add__12StateMachineP5State(machine, (State *)&content->states.unk_44);
    Add__12StateMachineP5State(machine, (State *)&content->states.unk_00);
    Add__12StateMachineP5State(machine, (State *)&content->states.unk_0C);
    Add__12StateMachineP5State(machine, (State *)&content->states.unk_18);
    Add__12StateMachineP5State(machine, (State *)&content->states.unk_24);
    Setup__12StateMachinePvi(machine, content->transient, D_L30_0025DE80);

    content->unk_80 = 0;
    content->unk_81 = 0;
    content->unk_84 = 0;
    content->unk_8A = 0;
    content->unk_88 = 1;
    content->unk_8B = 1;
    content->unk_90 = 12;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x985C7186, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);

    content->unk_58 = 0;
    MOBY_SnapMobyAnimRandStart__FP4MobyUi(self, 0);
    content->unk_5C = 0;
    content->upX = self->up.x;
    content->upZ = self->up.z;
    self->sub->postAnim = Nefarious_PostAnimCallback__FP4Moby;
    content->unk_89 = -1;
    self->flags |= 0x20;
    g_BombAttackMat.handle = DRAW_SetMaterialTexHandle__FUii(g_BombAttackMat.handle, g_ParticleTextureHandles[0x44]);
    g_BombStaticMat.handle = DRAW_SetMaterialTexHandle__FUii(g_BombStaticMat.handle, g_ParticleTextureHandles[0x17]);
    content->unk_8C = 0;
    {
        AVec3 scale;

        SetVec(&scale, 0.4f, 0.4f, 0.4f);
        SetScale(self->object, &scale);
    }
    if (self->object != 0)
        self->object->unk_130_49 = 0;
    return 1;
}
