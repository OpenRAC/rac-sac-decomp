/* Level06Box_Init__FP4Moby -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a box up: enters it in the dynamic world grid, finds its size from its form,
 * starts it waiting or falling and resets its four jet effects.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1CellBridge_Init__FP4Moby.c.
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

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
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

typedef struct JET_Effect {
    char pad_00[0x68];
} JET_Effect;

typedef struct BoxState {
    WorldGridTransientLink link;    /* 0x000 */
    JET_Effect jets[4];             /* 0x018 */
    VEC3 velocity;                  /* 0x1B8 */
    char pad_1C4[4];
    unsigned char size;             /* 0x1C8 */
    unsigned char field_1C9;        /* 0x1C9 */
    char pad_1CA[2];
    float field_1CC;                /* 0x1CC */
} BoxState;

typedef struct BoxParams {
    Moby *source;                   /* 0x00 */
} BoxParams;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

struct JET_EffectConfig;

extern WorldGrid G_dynaGrid[];
extern VEC3 G_ZeroVector;
extern const float D_L16_002B9600[];
extern const float D_L16_002B9630[];
extern struct JET_EffectConfig D_L16_003BC868;

extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2(
    JET_Effect *effect, const struct JET_EffectConfig *config, const VEC3 *position,
    const VEC3 *direction);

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

static __inline__ void CopyVector(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int Level06Box_Init__FP4Moby(Moby *self)
{
    BoxState *state = self->state;
    BoxParams *params = self->params;
    unsigned int formId;
    int i;

    self->drawDistance = 50;
    self->updateDistance = 50;
    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self));
    CopyVector(&state->velocity, &G_ZeroVector);
    formId = self->type->forms[self->form].id;
    if (formId == 0x18374A4D)
        state->size = 0;
    else if (formId == 0xA3B5C24B)
        state->size = 1;
    else if (formId == 0x9D559BC0)
        state->size = 2;
    if (params->source == 0 || params->source->mode == 0) {
        self->phase = 2;
    } else {
        state->velocity.y = D_L16_002B9630[state->size];
        self->phase = 0;
    }
    state->field_1C9 = 0;
    for (i = 0; i < 4; i++)
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2(
            &state->jets[i], &D_L16_003BC868, &self->pos, (const VEC3 *)&self->forward);
    state->field_1CC = D_L16_002B9600[state->size];
    return 1;
}
