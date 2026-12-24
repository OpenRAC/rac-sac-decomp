/* GCS_StartWaveGrid__FPC14GCS_WaveConfigi -- 1324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a wave of the space combat game that has the form of a grid: adds one spawner per cell,
 * as far as there is room, each placed around the wave's position with some randomness in its
 * place, delay and lifetime. The room left is set to the number of new spawners once that is
 * known, so the original holds this number twice. The first row and column come from a division
 * of zero by the number of columns, which the original performs.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

/* Three axes and an origin. */
typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct WaveFormation {
    int columns;                            /* 0x00 */
    int rows;                               /* 0x04 */
} WaveFormation;

/* What is added at random to a spawner: its place, its delay and its lifetime. */
typedef struct GCS_WaveJitter {
    VEC3 pos;                               /* 0x00 */
    float delay;                            /* 0x0C */
    float lifetime;                         /* 0x10 */
} GCS_WaveJitter;

typedef struct GCS_WaveConfig {
    int mode;                               /* 0x00 */
    WaveFormation *formation;               /* 0x04 */
    char pad_08[8];
    int type;                               /* 0x10 */
    VEC3 pos;                               /* 0x14 */
    float delay;                            /* 0x20 */
    float lifetime;                         /* 0x24 */
    const void *area;                       /* 0x28 */
    const void *behaviour;                  /* 0x2C */
    char pad_30[4];
    GCS_WaveJitter jitterMin;               /* 0x34 */
    char pad_48[0xC];
    GCS_WaveJitter jitterMax;               /* 0x54 */
    char pad_68[8];
    float yaw;                              /* 0x70 */
    float pitch;                            /* 0x74 */
    float roll;                             /* 0x78 */
    VEC3 scale;                             /* 0x7C */
    float delayScale;                       /* 0x88 */
    float lifetimeScale;                    /* 0x8C */
    float delayStep;                        /* 0x90 */
    unsigned char flags;                    /* 0x94 */
    char pad_95[3];
    unsigned int seed;                      /* 0x98 */
} GCS_WaveConfig;

typedef struct GCS_EntitySpawner {
    const GCS_WaveConfig *wave;             /* 0x00 */
    int flags;                              /* 0x04 */
    int reward;                             /* 0x08 */
    int index;                              /* 0x0C */
    int count;                              /* 0x10 */
    int type;                               /* 0x14 */
    VEC3 pos;                               /* 0x18 */
    float delay;                            /* 0x24 */
    float lifetime;                         /* 0x28 */
    const void *area;                       /* 0x2C */
    const void *behaviour;                  /* 0x30 */
} GCS_EntitySpawner;

#define MAX_SPAWNERS 0x800

typedef struct GCS {
    char pad_00[0x34];
    GCS_EntitySpawner spawners[MAX_SPAWNERS]; /* 0x34 */
    int numSpawners;                        /* 0x1A034 */
} GCS;

extern GCS g_gcs;
extern MATRIX43 D_L24_003A3078;
extern int GCS_GetWaveRewardIndex__Fii(int wave, int index);
extern int rand(void);
extern void VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(VEC3 *right, VEC3 *up, VEC3 *forward, float yaw, float pitch, float roll);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    SetVec3(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static __inline__ VEC3 *Row(MATRIX43 *m, int i)
{
    return &m->row[i];
}

/* Scales a matrix along its own axes. */
static __inline__ void ScaleMatrix(MATRIX43 *out, const MATRIX43 *in, const VEC3 *scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale->x, scale->y, scale->z);
}

static __inline__ int GivesReward(const GCS_WaveConfig *config)
{
    return !(config->flags & 1);
}

void GCS_StartWaveGrid__FPC14GCS_WaveConfigi(const GCS_WaveConfig *config, int wave)
{
    int numSpawners = g_gcs.numSpawners;
    const WaveFormation *formation = config->formation;
    GCS_EntitySpawner *first = &g_gcs.spawners[numSpawners];

    if (MAX_SPAWNERS - numSpawners > 0) {
        MATRIX43 local;
        MATRIX43 world;
        VEC3 cell;
        VEC3 offset;
        int columns = formation->columns;
        int rows = formation->rows;
        int room = MAX_SPAWNERS - numSpawners;
        int count = room;                   /* how many spawners are added */
        int total;
        int start;
        const MATRIX43 *space;
        float minX, minY, minZ, minDelay, minLifetime;
        float rangeX, rangeY, rangeZ, rangeDelay, rangeLifetime;
        float halfColumns, halfRows;
        float noise;
        int firstRow, firstColumn;

        if (columns * rows < count) {
            count = columns * rows;
        }
        total = numSpawners + count;
        room = count;

        space = &D_L24_003A3078;
        minX = config->jitterMin.pos.x;
        rangeX = (config->jitterMax.pos.x - minX) * (1.0f / 2147483648.0f);
        minY = config->jitterMin.pos.y;
        rangeY = (config->jitterMax.pos.y - minY) * (1.0f / 2147483648.0f);
        minZ = config->jitterMin.pos.z;
        rangeZ = (config->jitterMax.pos.z - minZ) * (1.0f / 2147483648.0f);
        minDelay = config->jitterMin.delay;
        rangeDelay = (config->jitterMax.delay - minDelay) * (1.0f / 2147483648.0f);
        minLifetime = config->jitterMin.lifetime;
        rangeLifetime = (config->jitterMax.lifetime - minLifetime) * (1.0f / 2147483648.0f);

        VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(Row(&local, 0), Row(&local, 1), Row(&local, 2), config->yaw, config->pitch, config->roll);
        SetVec3(Row(&local, 3), 0.0f, 0.0f, 0.0f);
        ScaleMatrix(&world, &local, &config->scale);
        AddVec3(&world.row[3], &world.row[3], &config->pos);
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&world, &world, space);

        halfColumns = (float)(columns - 1) * 0.5f;
        halfRows = (float)(rows - 1) * 0.5f;
        start = 0;
        firstRow = start / columns;
        firstColumn = start % columns;
        noise = (float)config->seed;
        cell.z = 0.0f;
        {
            GCS_EntitySpawner *spawner = first;
            GCS_EntitySpawner *end = first + room;
            int row;

            for (row = firstRow; row < rows; row++) {
                int column;

                cell.y = (float)row - halfRows;
                for (column = firstColumn; column < columns && spawner != end; column++, spawner++) {
                    int index, type;
                    const void *area;
                    const void *behaviour;
                    float noiseY, noiseZ, noiseDelay, noiseLifetime;
                    float delay, lifetime;

                    cell.x = (float)column - halfColumns;
                    index = spawner - first;
                    noiseY = (float)rand();
                    noiseZ = (float)rand();
                    noiseDelay = (float)rand();
                    noiseLifetime = (float)rand();
                    offset.x = minX + rangeX * noise;
                    offset.y = minY + rangeY * noiseY;
                    offset.z = minZ + rangeZ * noiseZ;
                    delay = (config->delay + (minDelay + rangeDelay * noiseDelay) + config->delayStep * (float)index) * config->delayScale;
                    lifetime = (config->lifetime + (minLifetime + rangeLifetime * noiseLifetime)) * config->lifetimeScale;
                    noise = noiseLifetime;

                    type = config->type;
                    area = config->area;
                    behaviour = config->behaviour;
                    spawner->wave = config;
                    spawner->flags = 0;
                    spawner->reward = GivesReward(config) ? GCS_GetWaveRewardIndex__Fii(wave, index) : -1;
                    spawner->index = index;
                    spawner->count = count;
                    spawner->type = type;
                    spawner->delay = delay;
                    spawner->lifetime = lifetime;
                    spawner->area = area;
                    spawner->behaviour = behaviour;
                    AddVec3(&spawner->pos, &cell, &offset);
                    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&spawner->pos, &world, &spawner->pos);
                }
            }
        }
        g_gcs.numSpawners = total;
    }
}
