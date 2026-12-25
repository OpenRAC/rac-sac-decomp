/* DestructibleCover_Init__FP4Moby -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a destructible cover up: finds the settings of its form, hands its avoid
 * trigger to the linked collection, picks a random start stage, enters the cover
 * in the dynamic world grid and looks its two sounds up. The search for the
 * settings goes on after a hit, and the address the sound lookup returns is not
 * used.
 *
 * The world grid part is adapted from rac-sac-decomp
 * src/levels/19_foundry/Lvl07PileOfLucre_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int modelId;           /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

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
    char pad_00[0x68];
} WorldGrid;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];
} SOUND_ASSET_HANDLE;

typedef struct CoverConfig {
    unsigned int modelId;           /* 0x00 */
    char pad_04[0x10];
    unsigned int attributes;        /* 0x14 */
    unsigned int pieceCounts[10];   /* 0x18 */
    unsigned int soundBank;         /* 0x40 */
    unsigned int hitSound;          /* 0x44 */
    unsigned int breakSound;        /* 0x48 */
} CoverConfig;

typedef struct CoverParams {
    Trigger *trigger;               /* 0x00 */
    Moby *collection;               /* 0x04 */
    int stageMin;                   /* 0x08 */
    int stageMax;                   /* 0x0C */
} CoverParams;

typedef struct TriggerList {
    Trigger *triggers[16];          /* 0x00 */
} TriggerList;

typedef struct CoverState {
    WorldGridTransientLink link;    /* 0x00 */
    unsigned int stage;             /* 0x18 */
    unsigned int nextPiece;         /* 0x1C */
    const CoverConfig *config;      /* 0x20 */
    SOUND_ASSET_HANDLE hitSound;    /* 0x24 */
    SOUND_ASSET_HANDLE breakSound;  /* 0x2C */
} CoverState;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

extern const CoverConfig D_L03_002D6E10[2];
extern WorldGrid G_dynaGrid[];
extern int rand(void);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void DestructibleCover_UpdateMeshGroups__FP4Moby(Moby *moby);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *found, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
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

static __inline__ int RandomBelow(int limit)
{
    if (limit != 0)
        return rand() % limit;
    return 0;
}

static __inline__ int RandomInt(int min, int max)
{
    return min + RandomBelow(max - min);
}

/* Moves the cover to a stage and past the pieces of the stages before it. */
static __inline__ void SetStage(CoverState *state, unsigned int stage)
{
    unsigned int i;

    state->nextPiece = 0;
    state->stage = stage;
    for (i = 0; i < state->stage; i++)
        state->nextPiece += state->config->pieceCounts[i];
}

int DestructibleCover_Init__FP4Moby(Moby *self)
{
    CoverState *state = self->state;
    CoverParams *params = self->params;
    unsigned int i;

    state->config = 0;
    for (i = 0; i < 2; i++) {
        if (D_L03_002D6E10[i].modelId == self->type->forms[self->form].modelId)
            state->config = &D_L03_002D6E10[i];
    }
    if (state->config != 0) {
        if (params->collection != 0 && params->trigger != 0) {
            Moby *collection = params->collection;
            TriggerList *list = collection->params;

            /* The collection holds 16 triggers and counts them in its mode. */
            if (collection->mode >= 16)
                return 0;
            list->triggers[collection->mode] = params->trigger;
            collection->mode++;
        }
        SetStage(state, RandomInt(params->stageMin, params->stageMax));
        InitTransient(&state->link, self);
        AddTransient(&state->link, GetCollisionAttributes(self) | state->config->attributes);
        DestructibleCover_UpdateMeshGroups__FP4Moby(self);
        LoadSound(&state->hitSound, state->config->soundBank, state->config->hitSound);
        LoadSound(&state->breakSound, state->config->soundBank, state->config->breakSound);
        return 1;
    }
    return 0;
}
