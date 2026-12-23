/* Lvl07Lock_Init__FP4Moby -- 708 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the lock up: enters it in the dynamic world grid, resolves its links, picks its
 * starting mode from the level's progress and loads its sound.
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
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float progress;                 /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* 0x0E */
    unsigned char grid;                       /* 0x0F */
    const Moby *owner;                        /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct Trigger Trigger;

/* One channel of the object that shows whether the lock is open. */
typedef struct LockChannel {
    char pad_00[0xC];
    float *value;                   /* 0x0C */
} LockChannel;

typedef struct LockDisplay {
    char pad_00[4];
    LockChannel *channels;          /* 0x04 */
} LockDisplay;

typedef struct LockParams {
    Moby *generators[4];            /* 0x00 */
    LockDisplay *display;           /* 0x10 */
    int channel;                    /* 0x14 */
    const Trigger *trigger;         /* 0x18 */
    short startStep;                /* 0x1C */
    short openStep;                 /* 0x1E */
} LockParams;

typedef struct LockState {
    WorldGridTransientLink link;    /* 0x00 */
    SOUND_ASSET_HANDLE sound;       /* 0x18 */
    int playing;                    /* 0x20 */
} LockState;

typedef struct GlobalVars {
    char pad_0000[0xF754];
    unsigned char progressStep;     /* 0xF754 */
    unsigned char progressSet;      /* 0xF755 */
} GlobalVars;

extern WorldGrid G_dynaGrid[];
extern GlobalVars *pGV;
extern int G_invalidSoundHandle;

extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(LockDisplay **link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(const Trigger **link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(Moby **link, int allowMissing);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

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
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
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

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

int Lvl07Lock_Init__FP4Moby(Moby *self)
{
    LockState *state = self->state;
    LockParams *params = self->params;
    unsigned int i;

    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self));

    if (MOBY_InitCurveLink__FP9CurveLink(&params->display)
        && params->display->channels[params->channel].value == 0)
        return 0;
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger);
    for (i = 0; i < 4.0f; i++)
        MOBY_InitMobyLink__FP8MobyLinkb(&params->generators[i], 0);

    if (pGV->progressSet) {
        if (pGV->progressStep >= params->openStep) {
            if (params->display != 0)
                *params->display->channels[params->channel].value = 1.0f;
            return -1;
        }
        if (pGV->progressStep >= params->startStep)
            self->mode = 0;
    }
    if (self->mode == 3)
        self->pos.y += 6.0f;
    self->phase = 0;
    self->progress = 0.0f;
    LoadSound(&state->sound, 0x6DBE0EA3, 0x6082BA32);
    state->playing = G_invalidSoundHandle;
    return 1;
}
