/* PirateSpawner_Init__FP4Moby -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a pirate spawner to the dynamic grid, resolves its triggers, draws the
 * first delays and registers it with its enemy wave. Fails when it has a spawn
 * trigger but lacks the data of the pirates.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
    float w;
} VEC3;

typedef struct Moby Moby;
typedef struct Trigger Trigger;

typedef struct SoundHandle {
    unsigned int value;             /* 0x00 */
} SoundHandle;

typedef struct TriggerLink {
    Trigger *trigger;               /* 0x00 */
} TriggerLink;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;           /* 0x4B */
} MobyType;

typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    Moby *owner;                    /* 0x04 */
} WorldGridIntersectResult;

typedef struct PirateSpawnerParams {
    float spreadAngle;              /* 0x00 */
    float weight0;                  /* 0x04 */
    float weight1;                  /* 0x08 */
    TriggerLink spawnTrigger;       /* 0x0C */
    TriggerLink gasTrigger;         /* 0x10 */
    float gasDelayMin;              /* 0x14 */
    float gasDelayMax;              /* 0x18 */
    float spawnDelayMin;            /* 0x1C */
    float spawnDelayMax;            /* 0x20 */
    int maxSpawned;                 /* 0x24 */
    int field_28;                   /* 0x28 */
    char pad_2C[0x38];
    int field_64;                   /* 0x64 */
    MobyLink wave;                  /* 0x68 */
    short field_6C;                 /* 0x6C */
} PirateSpawnerParams;

typedef struct PirateSpawnerState {
    WorldGridIntersectResult link;  /* 0x00 */
    float gasTimer;                 /* 0x08 */
    float spawnTimer;               /* 0x0C */
    int spawned;                    /* 0x10 */
    float emitCarry;                /* 0x14 */
    float radius;                   /* 0x18 */
    float radiusSpeed;              /* 0x1C */
    unsigned int sound;             /* 0x20 */
    unsigned char spawning;         /* 0x24 */
    unsigned char spawnsLeft;       /* 0x25 */
} PirateSpawnerState;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count;            /* 0x68 */
} EnemyWaveState;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    PirateSpawnerParams *params;    /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern SoundHandle G_invalidSoundHandle;

extern int rand(void);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*callback)(Moby *));

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

/* Registers a moby in the grid of its size. */
static __inline__ void InitGridLink(WorldGridIntersectResult *link, Moby *moby)
{
    VEC3 min;
    VEC3 max;
    MobyForm *form;
    unsigned int attributes;
    int bit;

    link->kind = 2;
    link->index = 0xFFFF;
    link->owner = moby;
    form = &moby->type->forms[moby->form];
    attributes = (moby->flags & 0x1420) | 1;
    if (form->unk_0C != 0) {
        attributes |= 0x80;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    bit = (moby->flags >> 3) & 1;
    if (bit != 0) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, moby)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.656613e-10f);
}

int PirateSpawner_Init__FP4Moby(Moby *self)
{
    PirateSpawnerState *state = self->state;
    PirateSpawnerParams *params = self->params;

    InitGridLink(&state->link, self);
    params->spreadAngle = params->spreadAngle * 3.14159274f / 180.0f;
    MOBY_InitTriggerLink__FP11TriggerLink(&params->gasTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->spawnTrigger);
    if (params->spawnTrigger.trigger != 0 && (params->field_28 == 0 || params->field_64 == 0)) {
        return 0;
    }
    state->gasTimer = RandRange(params->gasDelayMin, params->gasDelayMax);
    if (params->field_6C >= 0) {
        state->spawnTimer = RandRange(params->spawnDelayMin, params->spawnDelayMax);
    } else {
        state->spawnTimer = 0.0f;
    }
    state->spawned = 0;
    state->spawning = 0;
    state->spawnsLeft = 0;
    state->sound = G_invalidSoundHandle.value;
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)) {
        EnemyWaveState *wave = params->wave.moby->state;

        if (wave->count < 12) {
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self, 0);
        }
    }
    params->field_6C--;
    return 1;
}
