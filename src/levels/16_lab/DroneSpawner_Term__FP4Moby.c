/* DroneSpawner_Term__FP4Moby -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows up the spawner: takes it out of the world grid, shows and plays the
 * explosion, lets go of the bomb it was pulling in and starts the linked
 * spawner.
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

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

struct Moby;
struct Trigger;

typedef struct DroneSpawnerParams {
    void *bombTrigger;              /* 0x00 */
    struct Trigger *trigger_04;     /* 0x04 */
    struct Moby *moby_08;           /* 0x08 */
    char pad_0C[0x50];
    int field_5C;                   /* 0x5C */
} DroneSpawnerParams;

typedef struct DroneSpawnerState {
    unsigned short gridEntry;       /* 0x00 */
    char pad_02;
    unsigned char gridIndex;        /* 0x03 */
    char pad_04[0x10];
    struct Moby *bomb;              /* 0x14 */
    unsigned int spawner;           /* 0x18 */
} DroneSpawnerState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    DroneSpawnerParams *params;    /* 0x54 */
    DroneSpawnerState *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern const VEC3 D_L16_002B8D00;
extern const SOUND_ASSET_HANDLE D_L16_003B96E8;

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int entry);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag, float distance,
    unsigned char arg6, int arg7);
extern void TriggerCollection_Remove__FP4MobyP7Trigger(Moby *collection, struct Trigger *trigger);
extern void Spawner_Spawn__FUi(unsigned int spawner);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

#define POS(m) ((VEC3 *)&(m)->matrix.row[3])

static __inline__ void Vec3Sum(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void RemoveFromGrid(WorldGrid *grid, DroneSpawnerState *state)
{
    if (state->gridEntry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, state->gridEntry);
        state->gridEntry = 0xFFFF;
    }
}

void DroneSpawner_Term__FP4Moby(Moby *self)
{
    DroneSpawnerState *state = self->state;
    DroneSpawnerParams *params = self->params;
    VEC3 pos;

    RemoveFromGrid(&G_dynaGrid[state->gridIndex], state);
    Vec3Sum(&pos, POS(self), &D_L16_002B8D00);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &pos);
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0x2F6BF059);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003B96E8, 1.0f, 1.0f, 1,
        1.0f, 0, 0);
    if (state->bomb != 0)
        state->bomb->timer = 0.0f;
    TriggerCollection_Remove__FP4MobyP7Trigger(params->moby_08, params->trigger_04);
    if (params->field_5C != 0 && state->spawner != 0xFFFFFFFF)
        Spawner_Spawn__FUi(state->spawner);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
