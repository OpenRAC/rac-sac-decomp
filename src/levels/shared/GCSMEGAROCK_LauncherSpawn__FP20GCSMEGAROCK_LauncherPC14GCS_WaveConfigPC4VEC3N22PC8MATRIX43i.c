/* GCSMEGAROCK_LauncherSpawn__FP20GCSMEGAROCK_LauncherPC14GCS_WaveConfigPC4VEC3N22PC8MATRIX43i -- 1420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the ships of a wave that are due from a launcher: each gets its place in the wave's
 * grid with some random spread, and a random point of the door to start from. Returns 0
 * once the whole wave is out. The first random number of a ship is the last one of the
 * ship before it. The number of cells of the grid is kept twice, as the count given
 * to the ships and as the divisor of their index, as in the retail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct WaveGrid {
    int columns;                            /* 0x00 */
    int rows;                               /* 0x04 */
} WaveGrid;

typedef struct WaveValues {
    VEC3 pos;                               /* 0x00 */
    float delay;                            /* 0x0C */
    float timer;                            /* 0x10 */
} WaveValues;

typedef struct SpawnVolume {
    int type;                               /* 0x00 */
    VEC3 start;                             /* 0x04 */
    VEC3 end;                               /* 0x10 */
} SpawnVolume;

typedef struct SpawnConfig {
    const SpawnVolume *volume;              /* 0x00 */
    float minScale;                         /* 0x04 */
    float maxScale;                         /* 0x08 */
} SpawnConfig;

typedef struct GCS_WaveConfig {
    int unk_00;
    const WaveGrid *grid;                   /* 0x04 */
    char pad_08[8];
    int type;                               /* 0x10 */
    WaveValues base;                        /* 0x14 */
    const SpawnConfig *spawn;               /* 0x28 */
    const void *config;                     /* 0x2C */
    int unk_30;
    WaveValues low;                         /* 0x34 */
    char pad_48[0xC];
    WaveValues high;                        /* 0x54 */
    char pad_68[8];
    float yaw;                              /* 0x70 */
    float pitch;                            /* 0x74 */
    float roll;                             /* 0x78 */
    VEC3 scale;                             /* 0x7C */
    float delayScale;                       /* 0x88 */
    float timerScale;                       /* 0x8C */
    float extraDelay;                       /* 0x90 */
} GCS_WaveConfig;

typedef struct GCSMEGAROCK_Launcher {
    const GCS_WaveConfig *wave;             /* 0x00 */
    float timer;                            /* 0x04 */
    int index;                              /* 0x08 */
    int count;                              /* 0x0C */
} GCSMEGAROCK_Launcher;

typedef struct GCS_EntitySpawner {
    const GCS_WaveConfig *wave;             /* 0x00 */
    int unk_04;                             /* 0x04 */
    int reward;                             /* 0x08 */
    int index;                              /* 0x0C */
    int count;                              /* 0x10 */
    int type;                               /* 0x14 */
    VEC3 target;                            /* 0x18 */
    int unk_24;                             /* 0x24 */
    float timer;                            /* 0x28 */
    const SpawnConfig *spawn;               /* 0x2C */
    const void *config;                     /* 0x30 */
} GCS_EntitySpawner;

#define RAND_SCALE (1.0f / 2147483648.0f)

extern const MATRIX43 D_L24_003A3078;

extern int rand(void);
extern void VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(VEC3 *right, VEC3 *up, VEC3 *forward,
    float yaw, float pitch, float roll);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *in, float x, float y, float z);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void GCS_EntityEmit__FPC17GCS_EntitySpawner(const GCS_EntitySpawner *spawner);

static __inline__ void VEC_Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VEC_AddTo(VEC3 *v, const VEC3 *b)
{
    VEC_Set(v, v->x + b->x, v->y + b->y, v->z + b->z);
}

static __inline__ VEC3 *Row(MATRIX43 *m, int i)
{
    return &m->row[i];
}

static __inline__ void MultiplyMatrix(MATRIX43 *m, const MATRIX43 *by)
{
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(m, m, by);
}

static __inline__ void ScaleMatrix(MATRIX43 *out, const MATRIX43 *in, const VEC3 *scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale->x, scale->y, scale->z);
}

int GCSMEGAROCK_LauncherSpawn__FP20GCSMEGAROCK_LauncherPC14GCS_WaveConfigPC4VEC3N22PC8MATRIX43i(
    GCSMEGAROCK_Launcher *launcher, const GCS_WaveConfig *wave, const VEC3 *target,
    const VEC3 *center, const VEC3 *extent, const MATRIX43 *door, int unk_04)
{
    const MATRIX43 *world;
    MATRIX43 rotation;
    MATRIX43 matrix;
    float lowX, rangeX, lowY, rangeY, lowZ, rangeZ;
    float lowDelay, rangeDelay, lowTimer, rangeTimer;
    float doorLowX, doorRangeX, doorLowY, doorRangeY, doorLowZ, doorRangeZ;
    float random;
    int columns;
    int rows;
    int total;
    int cells;

    if (launcher->index == launcher->count)
        return 0;
    launcher->timer -= 1.0f;
    if (launcher->timer > 0.0f)
        return 1;

    world = &D_L24_003A3078;
    lowX = wave->low.pos.x;
    rangeX = (wave->high.pos.x - lowX) * RAND_SCALE;
    lowY = wave->low.pos.y;
    rangeY = (wave->high.pos.y - lowY) * RAND_SCALE;
    lowZ = wave->low.pos.z;
    rangeZ = (wave->high.pos.z - lowZ) * RAND_SCALE;
    lowDelay = wave->low.delay;
    rangeDelay = (wave->high.delay - lowDelay) * RAND_SCALE;
    lowTimer = wave->low.timer;
    rangeTimer = (wave->high.timer - lowTimer) * RAND_SCALE;
    doorLowX = center->x - extent->x;
    doorRangeX = extent->x * (2.0f * RAND_SCALE);
    doorLowY = center->y - extent->y;
    doorRangeY = extent->y * (2.0f * RAND_SCALE);
    doorLowZ = center->z - extent->z;
    doorRangeZ = extent->z * (2.0f * RAND_SCALE);

    VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(&rotation.row[0], &rotation.row[1], &rotation.row[2],
        wave->yaw, wave->pitch, wave->roll);
    VEC_Set(Row(&rotation, 3), 0.0f, 0.0f, 0.0f);
    ScaleMatrix(&matrix, &rotation, &wave->scale);
    VEC_AddTo(&matrix.row[3], &wave->base.pos);
    MultiplyMatrix(&matrix, world);

    columns = wave->grid->columns;
    rows = wave->grid->rows;
    random = rand();
    total = columns * rows;
    cells = total;
    for (;;) {
        GCS_EntitySpawner spawner;
        VEC3 place;
        VEC3 spread;
        VEC3 doorPoint;
        VEC3 start;
        SpawnVolume volume;
        SpawnConfig spawn;
        int index = launcher->index % cells;
        float randomY, randomZ, randomDelay, randomTimer;
        float randomDoorX, randomDoorY, randomDoorZ;
        float delay;
        float timer;

        VEC_Set(&place, index % columns - (columns - 1) * 0.5f,
            index / columns - (rows - 1) * 0.5f, 0.0f);
        randomY = rand();
        randomZ = rand();
        randomDelay = rand();
        randomTimer = rand();
        randomDoorX = rand();
        randomDoorY = rand();
        randomDoorZ = rand();
        VEC_Set(&spread, lowX + rangeX * random, lowY + rangeY * randomY, lowZ + rangeZ * randomZ);
        delay = (lowDelay + rangeDelay * randomDelay + wave->extraDelay) * wave->delayScale;
        timer = (wave->base.timer + (lowTimer + rangeTimer * randomTimer)) * wave->timerScale;
        VEC_Set(&doorPoint, doorLowX + doorRangeX * randomDoorX, doorLowY + doorRangeY * randomDoorY,
            doorLowZ + doorRangeZ * randomDoorZ);
        random = randomDoorZ;
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&start, door, &doorPoint);

        volume.type = 0;
        volume.start = start;
        volume.end = *target;
        spawn = *wave->spawn;
        spawn.volume = &volume;
        spawner.wave = wave;
        spawner.unk_04 = unk_04;
        spawner.reward = -1;
        spawner.index = index;
        spawner.count = total;
        spawner.type = wave->type;
        spawner.unk_24 = 0;
        spawner.timer = timer;
        spawner.spawn = &spawn;
        spawner.config = wave->config;
        VEC_Add(&spawner.target, &place, &spread);
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&spawner.target, &matrix, &spawner.target);
        GCS_EntityEmit__FPC17GCS_EntitySpawner(&spawner);

        launcher->index++;
        if (launcher->index == launcher->count)
            break;
        launcher->timer += delay;
        if (launcher->timer > 0.0f)
            return 1;
    }
    return 1;
}
