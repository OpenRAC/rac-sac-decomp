/* Level05Elevator_Update__FP4Mobyf -- 960 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the elevator once its controller is ready and the player stands on
 * it, then raises it with its loop sound until it reaches the top, refreshes
 * its collision grid link and carries the active player along.
 * Adapted from rac-sac-decomp src/levels/03_prison/ArenaHunterDrone_Moved__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                                /* 0x0 */
    float y;                                /* 0x4 */
    float z;                                /* 0x8 */
} VEC3;

typedef struct SoundHandle {
    unsigned int id;
} SoundHandle;

typedef struct Moby Moby;

typedef struct FormInfo {
    char pad_00[0xC];
    int solid;                              /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
    char pad_18[0x1C];
} FormInfo;

typedef struct MobyType {
    char pad_00[4];
    FormInfo *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                     /* 0x0E */
    unsigned char grid;                     /* 0x0F */
    const Moby *owner;                      /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct ElevatorState {
    WorldGridTransientLink link;            /* 0x00 */
    unsigned char field_18;                 /* 0x18 */
    char pad_19[3];
    unsigned int sound;                     /* 0x1C */
} ElevatorState;

typedef struct ElevatorParams {
    Moby *controller;                       /* 0x00 */
    void *trigger;                          /* 0x04 */
} ElevatorParams;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                          /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    ElevatorParams *params;                 /* 0x54 */
    ElevatorState *state;                   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
};

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 position;                          /* 0x030 */
    char pad_03C[0x198];
    float field_1D4;                        /* 0x1D4 */
    float field_1D8;                        /* 0x1D8 */
    float field_1DC;                        /* 0x1DC */
    char pad_1E0[0x4C];
    Moby *groundMoby;                       /* 0x22C */
    char pad_230[0x34];
    unsigned int flags;                     /* 0x264 */
    char pad_268[0x60];
    VEC3 field_2C8;                         /* 0x2C8 */
    char pad_2D4[0xD4];
    VEC3 field_3A8;                         /* 0x3A8 */
} PLAYER;

typedef struct PlayerRef {
    PLAYER *player;
} PlayerRef;

extern WorldGrid G_dynaGrid[];
extern SoundHandle G_level05Elevator_soundAsset;
extern int G_invalidSoundHandle;
extern PlayerRef g_pActivePlayer;

extern int Level05Elevator_IsPlayerOnOrOver__FP4Mobyf(Moby *self, float height);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *asset, float volume, float pitch, int positional, float distance, unsigned char channel, int looped);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int immediate);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(const void *trigger, float *x, float *z);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const FormInfo *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solid != 0 ? 0x80 : 0);

    if (form->field_10 != 0)
        attributes |= 0x100;
    if (form->field_14 != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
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

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void ReinsertTransient(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    UnlinkTransient(link);
    InsertTransient(link, min, max, attributes, grid);
}

/* An owner without a collision box leaves the grid. */
static __inline__ void UpdateTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        ReinsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        UnlinkTransient(link);
}

static __inline__ void SetVector(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVector(VEC3 *v, const VEC3 *a)
{
    v->x = a->x;
    v->y = a->y;
    v->z = a->z;
}

static __inline__ void AddVector(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

/* One component of a vector by its number. */
static __inline__ float *VectorComponent(VEC3 *v, int index)
{
    return &v->x + index;
}

/* Keeps the player out of the trigger and lets the platform carry him. */
static __inline__ void CarryPlayer(Moby *self, ElevatorParams *params)
{
    VEC3 position;
    VEC3 step;
    PLAYER *player;

    CopyVector(&position, &g_pActivePlayer.player->position);
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &position)) {
        TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(params->trigger, VectorComponent(&position, 0), VectorComponent(&position, 2));
        PLAYER_SetPosition__FPC4VEC3(&position);
    }
    g_pActivePlayer.player->flags |= 0x800000;
    SetVector(&step, 0.0f, 0.185666665f, 0.0f);
    SetVector(&step, step.x * 0.7f, step.y * 0.7f, step.z);
    player = g_pActivePlayer.player;
    AddVector(&player->field_3A8, &step);
    if (player->groundMoby == self && (player->flags & 2)) {
        player->field_1D8 = player->field_1D4 = self->position.y;
        player->position.y = self->position.y;
        player->field_1DC = 0.0f;
    } else {
        AddVector(&player->field_2C8, &step);
    }
}

void Level05Elevator_Update__FP4Mobyf(Moby *self, float dt)
{
    ElevatorParams *params = self->params;
    ElevatorState *state = self->state;

    if (self->phase == 2) {
        return;
    }
    if (self->phase == 0 && params->controller->mode == 5) {
        if (Level05Elevator_IsPlayerOnOrOver__FP4Mobyf(self, 5.0f)) {
            self->phase = 1;
            return;
        }
    }
    if (self->phase != 1) {
        return;
    }
    if (!SOUND_IsHandleValid__FUi(state->sound)) {
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &G_level05Elevator_soundAsset, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    self->position.y += 0.185666665f;
    if (self->position.y >= -0.66f) {
        self->position.y = -0.66f;
        self->phase = 2;
        state->field_18 = 0;
        if (SOUND_IsHandleValid__FUi(state->sound)) {
            SOUND_StopPositionalSound__FUib(state->sound, 0);
            state->sound = G_invalidSoundHandle;
        }
    }
    UpdateTransient(&state->link, GetFormAttributes(self, (self->flags >> 3) & 1));
    CarryPlayer(self, params);
}
