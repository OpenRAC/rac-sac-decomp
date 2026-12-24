/* Spore_Init__FP4Moby -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a spore up: its content, health and random heading, its idle animation, and
 * its entry in the dynamic world grid.
 * The retail code clears one field twice, in the construction of the content and
 * again in the setup; both writes are kept.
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

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    struct MobyAnim *anim;          /* 0x48 */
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
    link->owner = owner;
    link->kind = 2;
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

typedef struct TriggerLink TriggerLink;

typedef struct SporeState {
    float health;                   /* 0x00 */
    const void *vtable;             /* 0x04 */
    WorldGridTransientLink link;    /* 0x08 */
    VEC3 velocity;                  /* 0x20 */
    unsigned char unk_2C;           /* 0x2C */
    unsigned char unk_2D;           /* 0x2D */
    char pad_2E[2];
    int unk_30;                     /* 0x30 */
} SporeState;

extern const int _vt$12EnemyContent[];
extern int G_levelId;
extern VEC3 G_ZeroVector;
extern int rand(void);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *rotation, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a,
                                                        const MATRIX4 *b);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *moby, unsigned int anim,
                                                        float blend, int hold, int loop,
                                                        float start);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern void Spore_PostAnimCallback__FP4Moby(Moby *self);

static __inline__ SporeState *Construct(SporeState *state)
{
    if (state != 0) {
        state->vtable = _vt$12EnemyContent;
        state->unk_30 = 0;
    }
    return state;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float RandomRange(float low, float high)
{
    float span = high - low;

    return low + (float)rand() * (1.0f / 2147483648.0f) * span;
}

int Spore_Init__FP4Moby(Moby *self)
{
    TriggerLink *trigger = self->params;
    SporeState *state = Construct(self->state);
    MATRIX4 rotation;

    self->flags |= 0x1001000;
    self->drawDistance = 30;
    self->updateDistance = 30;
    self->anim->postAnimCallback = Spore_PostAnimCallback__FP4Moby;
    state->unk_2C = 0;
    state->unk_2D = 0;
    state->health = ENEMYSTATS_GetHealth__FUiUib(0x87610D90, G_levelId,
                                                 GLOBALVARS_IsInReplayMode__Fv());
    CopyVector(&state->velocity, &G_ZeroVector);
    state->unk_30 = 0;
    VEC_ConstructRotYMat4__FP7MATRIX4f(&rotation, RandomRange(0.0f, 6.2831855f));
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&self->matrix, &rotation, &self->matrix);
    MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self) | 0x10);
    MOBY_InitTriggerLink__FP11TriggerLink(trigger);
    return 1;
}
