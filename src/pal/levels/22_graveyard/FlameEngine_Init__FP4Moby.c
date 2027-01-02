/* FlameEngine_Init__FP4Moby -- 844 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets a flame engine up: resolves its trigger links, derives the sizes and rates
 * of its two flames from its height, and enters it in the dynamic world grid.
 * The result of the first link is not used.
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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float range;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern float sqrtf(float x);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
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

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitStatic(WorldGridIntersectResult *link, const Moby *owner, int kind)
{
    link->owner = owner;
    link->kind = kind;
    link->cell = 0xFFFF;
}

static __inline__ void AddStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct Trigger Trigger;

typedef struct TriggerLink {
    Trigger *trigger;               /* 0x00 */
} TriggerLink;

typedef struct FlameEngineParams {
    char pad_00[8];
    float period;                   /* 0x08 */
    float range;                    /* 0x0C */
    TriggerLink blossomTrigger;     /* 0x10 */
    TriggerLink trigger;            /* 0x14 */
} FlameEngineParams;

typedef struct FlameEngineState {
    WorldGridIntersectResult link;  /* 0x00 */
    float height;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    float unk_14;                   /* 0x14 */
    float unk_18;                   /* 0x18 */
    float unk_1C;                   /* 0x1C */
    float unk_20;                   /* 0x20 */
    float unk_24;                   /* 0x24 */
    float unk_28;                   /* 0x28 */
    float unk_2C;                   /* 0x2C */
    float unk_30;                   /* 0x30 */
    float unk_34;                   /* 0x34 */
    float unk_38;                   /* 0x38 */
    float unk_3C;                   /* 0x3C */
    float unk_40;                   /* 0x40 */
    unsigned int unk_44;            /* 0x44 */
    float unk_48;                   /* 0x48 */
    float unk_4C;                   /* 0x4C */
    unsigned char unk_50;           /* 0x50 */
    float unk_54;                   /* 0x54 */
    float unk_58;                   /* 0x58 */
    float unk_5C;                   /* 0x5C */
    float unk_60;                   /* 0x60 */
    float unk_64;                   /* 0x64 */
    float unk_68;                   /* 0x68 */
    float unk_6C;                   /* 0x6C */
    float unk_70;                   /* 0x70 */
    float unk_74;                   /* 0x74 */
    float unk_78;                   /* 0x78 */
    unsigned int unk_7C;            /* 0x7C */
    float unk_80;                   /* 0x80 */
    float unk_84;                   /* 0x84 */
    unsigned char unk_88;           /* 0x88 */
    char pad_89[3];
    unsigned char blossomed;        /* 0x8C */
} FlameEngineState;

extern int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

int FlameEngine_Init__FP4Moby(Moby *self)
{
    FlameEngineParams *params = self->params;
    FlameEngineState *state = self->state;

    self->drawDistance = 50;
    self->updateDistance = 50;
    MOBY_InitTriggerLink__FP11TriggerLink(&params->blossomTrigger);
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger))
        return 0;
    state->height = Length(&self->matrix.row[2]);
    state->unk_0C = 0.0f;
    state->unk_10 = 0.0f;
    state->unk_14 = 10.0f * (1.0f / 50.0f) / (float)(int)(params->period * 25.0f);
    state->unk_18 = 15.0f * (1.0f / 50.0f) / (float)(int)(params->period * 25.0f);
    state->unk_1C = state->height * 0.5f;
    state->unk_20 = state->height * 0.7f;
    state->unk_24 = state->height * 1.25f;
    state->unk_28 = state->height * 1.75f;
    state->unk_2C = 15.0f;
    state->unk_30 = 20.0f;
    state->unk_34 = 0.0f;
    state->unk_38 = 0.0f;
    state->unk_3C = 0.0f;
    state->unk_40 = 6.2831855f * (1.0f / 50.0f);
    state->unk_44 = 0xFFFFFFFF;
    state->unk_48 = 1.0f;
    state->unk_4C = 1.0f;
    state->unk_50 = 1;
    state->unk_54 = state->height;
    state->unk_58 = state->height * 1.5f;
    state->unk_5C = state->height * 2.5f;
    state->unk_60 = state->height * 3.0f;
    state->unk_64 = 20.0f;
    state->unk_68 = 25.0f;
    state->unk_6C = 0.0f;
    state->unk_70 = 0.0f;
    state->unk_74 = 0.0f;
    state->unk_78 = 6.2831855f * (1.0f / 50.0f);
    state->unk_7C = 0x30000000;
    state->unk_80 = 1.0f;
    state->unk_84 = 1.0f;
    state->unk_88 = 0;
    state->blossomed = 0;
    self->phase = 2;
    self->mode = 0;
    self->range = params->range;
    InitStatic(&state->link, self, 2);
    AddStatic(&state->link, GetCollisionAttributes(self));
    self->drawFlags = 0x18;
    return 1;
}
