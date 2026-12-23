/* SensorDog_Term__FP4Moby -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases a sensor dog: frees its enemy controller slot, plays its explosion when
 * it was destroyed, unlinks it from the dynamic grid and ends its attached effects.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct WorldGridIntersectResult {
    unsigned short index;                   /* 0x00 */
    unsigned char unk_02;
    unsigned char grid;                     /* 0x03 */
    const struct Moby *owner;               /* 0x04 */
} WorldGridIntersectResult;

typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct EnemyControllerState {
    EnemySlot slots[12];            /* 0x000 */
    char pad_180[0x14];
    unsigned char unk_194;          /* 0x194 */
} EnemyControllerState;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
} Navigate;

typedef struct EffectCallback EffectCallback;

typedef struct EffectVtable {
    char pad_00[0x10];
    short destroyDelta;             /* 0x10 */
    short destroyIndex;
    void (*destroy)(void *self, Moby *moby); /* 0x14 */
    char pad_18[8];
    short detachDelta;              /* 0x20 */
    short detachIndex;
    int (*detach)(void *self, Moby *moby); /* 0x24 */
} EffectVtable;

struct EffectCallback {
    char pad_00[8];
    const EffectVtable *vtbl;             /* 0x08 */
};

typedef struct EffectCallbackManager {
    EffectCallback *first;          /* 0x00 */
} EffectCallbackManager;

typedef struct SensorDogContent {
    char pad_00[8];
    WorldGridIntersectResult link;  /* 0x008 */
    unsigned int slot;              /* 0x010 */
    char pad_14[0x178];
    EffectCallbackManager effects;  /* 0x18C */
} SensorDogContent;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *params;               /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct SOUND_ASSET_HANDLE {
    int unk_00;
    int unk_04;
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L01_003B0CF0;
extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);
extern void *memset(void *dst, int value, unsigned int size);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const Moby *moby, unsigned int id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC4 *pos);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound,
    const VEC4 *pos, float volume, float pitch, int flag, float a, float b, float c);

static __inline__ void Unlink(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

static __inline__ void ReleaseSlot(Navigate *navigate, unsigned int slot)
{
    if (slot != 0xFF) {
        EnemyControllerState *state = navigate->controller->state;
        EnemySlot *entry = &state->slots[slot];

        if (entry->flags & 1) {
            state->unk_194--;
        }
        memset(entry, 0, sizeof(EnemySlot));
    }
}

static __inline__ void EndEffects(EffectCallbackManager *manager, Moby *moby)
{
    while (manager->first != 0) {
        EffectCallback *effect = manager->first;

        effect->vtbl->detach((char *)effect + effect->vtbl->detachDelta, moby);
        effect->vtbl->destroy((char *)effect + effect->vtbl->destroyDelta, moby);
    }
}

void SensorDog_Term__FP4Moby(Moby *self)
{
    SensorDogContent *state;

    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    state = self->state;
    ReleaseSlot(self->params, state->slot);
    if (self->flags & 8) {
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(self, 0x1E87BBD);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x16, &self->pos);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L01_003B0CF0, &self->pos, 1.0f, 1.0f,
            1, 1.0f, 1.0f, 1.0f);
    }
    Unlink(&G_dynaGrid[state->link.grid], &state->link);
    EndEffects(&state->effects, self);
}
