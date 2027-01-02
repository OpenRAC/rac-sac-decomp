/* Arena4Shower_Update__FP4Mobyf -- 1104 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one shower: waits for the player to step on its button, charges up, runs
 * while pushing the enemies caught in it towards the drain, then cools down.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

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
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

/* A moving object's entry in the world grid. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;     /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                      /* 0x0E */
    unsigned char grid;                      /* 0x0F */
    const Moby *owner;                       /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct ShowerParams {
    Moby *drain;                    /* 0x00 */
} ShowerParams;

typedef struct ShowerState {
    WorldGridTransientLink link;    /* 0x00 */
    char pad_18[0x3C];
    unsigned char switchedOff;      /* 0x54 */
    unsigned int readySound;        /* 0x58 */
} ShowerState;

enum {
    SHOWER_INACTIVE,
    SHOWER_READY,
    SHOWER_CHARGING,
    SHOWER_ON,
    SHOWER_COOLING,
    SHOWER_BROKEN
};

extern PLAYER *g_pActivePlayer;
extern WorldGrid G_dynaGrid[];
extern const VEC3 D_L21_002C7AA8;
extern SoundHandle D_L21_003CCD80[3];

extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound,
    float volume, float pitch, int b, float distance, unsigned char c, int d);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern Moby *MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(
    const VEC3 *point, float length, int a, int b, int c, int category);
extern void Arena4_CoolArena__Fv(void);
extern void Arena4Drain_Open__FP4Moby(Moby *drain);
extern void Arena4Drain_Close__FP4Moby(Moby *drain);
extern void Arena4Shower_DoEffectsOff__FP4Moby(Moby *self);
extern void Arena4Shower_DoEffectsCharging__FP4Moby(Moby *self);
extern void Arena4Shower_DoEffectsOn__FP4Moby(Moby *self);
extern void Arena4Shower_CollectEnemies__FP4Moby(Moby *self);
extern void Arena4Shower_PushEnemies__FP4Moby(Moby *self);
extern void Arena4Shower_UncollectEnemies__FP4Moby(Moby *self);

static __inline__ void AddTo(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void Relink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                              unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max,
                                                                   attributes);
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

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1;

    if (form->solidMesh != 0)
        attributes |= 0x80;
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

static __inline__ void UpdateLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        Relink(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        Unlink(link);
}

void Arena4Shower_Update__FP4Mobyf(Moby *self, float dt)
{
    ShowerParams *params = self->params;
    ShowerState *state = self->state;
    VEC3 feet = D_L21_002C7AA8;

    AddTo(&feet, &g_pActivePlayer->pos);
    self->timer -= 1.0f;
    if (self->timer < 0.0f)
        self->timer = 0.0f;

    switch (self->mode) {
    case SHOWER_INACTIVE:
        self->color = 0xFF222222;
        self->flags |= 0x40;
        break;
    case SHOWER_READY:
        if (state->switchedOff) {
            self->mode = SHOWER_INACTIVE;
            MOBY_StopSound__FUi(state->readySound);
            state->readySound = 0;
            break;
        }
        if (state->readySound == 0) {
            state->readySound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                self, &D_L21_003CCD80[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        if (MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(&feet, 2.0f, 0x29, 1,
                                                                                  0x10, 0) == self) {
            self->mode = SHOWER_CHARGING;
            self->timer = 37.0f;
            self->pos.y -= 0.1f;
            MOBY_StopSound__FUi(state->readySound);
            state->readySound = 0;
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L21_003CCD80[1], 1.0f, 1.0f,
                                                                  1, 1.0f, 0, 0);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L21_003CCD80[2], 1.0f, 1.0f,
                                                                  1, 1.0f, 0, 0);
            UpdateLink(&state->link, GetFormAttributes(self, (self->flags >> 3) & 1));
        }
        Arena4Shower_DoEffectsOff__FP4Moby(self);
        break;
    case SHOWER_CHARGING:
        if (self->timer <= 0.0f) {
            self->mode = SHOWER_ON;
            self->timer = 50.0f;
            Arena4_CoolArena__Fv();
        }
        Arena4Shower_DoEffectsCharging__FP4Moby(self);
        break;
    case SHOWER_ON:
        Arena4Shower_DoEffectsOn__FP4Moby(self);
        Arena4Shower_CollectEnemies__FP4Moby(self);
        Arena4Shower_PushEnemies__FP4Moby(self);
        Arena4Drain_Open__FP4Moby(params->drain);
        if (self->timer <= 0.0f) {
            self->mode = SHOWER_COOLING;
            self->timer = 625.0f;
            Arena4Drain_Close__FP4Moby(params->drain);
            Arena4Shower_UncollectEnemies__FP4Moby(self);
        }
        break;
    case SHOWER_COOLING:
        if (self->timer <= 0.0f) {
            self->mode = SHOWER_READY;
            self->pos.y += 0.1f;
        }
        break;
    case SHOWER_BROKEN:
        Arena4Shower_DoEffectsOn__FP4Moby(self);
        break;
    }
}
