/* GCS_StartWaveLetter__FPC14GCS_WaveConfigi -- 1500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a wave of the space combat game that has the form of a text: takes the next of the
 * texts and adds one spawner per dot of its letters, as far as there is room, each placed
 * around the wave's position with some randomness in its place, delay and lifetime.
 *
 * As in the retail code: the number of the text is stored once before it is wrapped and once
 * after, the first row and column come from a division of zero by the width of the text, the
 * random offset of a dot is also stored on the stack, where nothing reads it, and the function
 * ends with a loop over the new spawners that does nothing.
 *
 * Note: the body of that last loop is a check that nobody reads, whether the text and the new
 * spawners fit. The check leaves no instruction. Its trace: the registers it needs are taken, so
 * the counter of the loop gets a register of its own and does not stay in the one that the
 * number of spawners is loaded into. Which values the check reads is not visible.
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

typedef struct GCS {
    char pad_00[0x34];
    GCS_EntitySpawner spawners[0x800]; /* 0x34 */
    int numSpawners;                        /* 0x1A034 */
} GCS;

extern GCS g_gcs;
extern MATRIX43 D_L24_003A3078;
extern unsigned int g_gcs_curtextId;
extern char D_L24_00222050[113][64];
extern unsigned char visibilityTable[][6 * 6];
extern int visibilityCountsTable[];
extern void GCS_SetupTextTables__Fv(void);
extern unsigned int strlen(const char *s);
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

/* The three axes for a yaw, a pitch and a roll. */
static __inline__ void SetAngles(MATRIX43 *m, float yaw, float pitch, float roll)
{
    VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(Row(m, 0), Row(m, 1), Row(m, 2), yaw, pitch, roll);
}

/* Number of dots of a text. */
static __inline__ int CountDots(const char *text, int length)
{
    int dots = 0;
    int i;

    for (i = 0; i < length; i++) {
        dots += visibilityCountsTable[text[i] - ' '];
    }
    return dots;
}

/* Tells whether the dot at a column, counted from the end of the text, and a row is set. */
static __inline__ int IsVisible(const char *text, unsigned int place, int row)
{
    return visibilityTable[text[place / 6] - ' '][place % 6 + (6 - 1 - row) * 6];
}

void GCS_StartWaveLetter__FPC14GCS_WaveConfigi(const GCS_WaveConfig *config, int wave)
{
    int numSpawners;
    GCS_EntitySpawner *first;
    int room;

    GCS_SetupTextTables__Fv();
    numSpawners = g_gcs.numSpawners;
    first = &g_gcs.spawners[numSpawners];
    room = 0x800 - numSpawners;
    if (room > 0) {
        MATRIX43 local;
        MATRIX43 world;
        VEC3 cell;
        VEC3 offset;
        int id;
        const char *text;
        int width, length, columns, rows, dots;
        int count, total, added;
        int start;
        const MATRIX43 *space;
        float minX, minY, minZ, minDelay, minLifetime;
        float rangeX, rangeY, rangeZ, rangeDelay, rangeLifetime;
        float halfColumns;
        float noise;
        int firstRow, firstColumn;
        int i, fits;

        g_gcs_curtextId++;
        id = g_gcs_curtextId % 113;
        g_gcs_curtextId = id;
        text = D_L24_00222050[id];
        length = strlen(text);
        columns = length * 6;
        width = columns;
        rows = 6;
        dots = CountDots(text, length);
        count = room;
        if (dots < room) {
            count = dots;
        }
        total = numSpawners + count;
        added = count;
        noise = (float)config->seed;

        space = &D_L24_003A3078;
        minX = config->jitterMin.pos.x;
        minY = config->jitterMin.pos.y;
        minZ = config->jitterMin.pos.z;
        minDelay = config->jitterMin.delay;
        minLifetime = config->jitterMin.lifetime;
        rangeX = (config->jitterMax.pos.x - minX) * (1.0f / 2147483648.0f);
        rangeY = (config->jitterMax.pos.y - minY) * (1.0f / 2147483648.0f);
        rangeZ = (config->jitterMax.pos.z - minZ) * (1.0f / 2147483648.0f);
        rangeDelay = (config->jitterMax.delay - minDelay) * (1.0f / 2147483648.0f);
        rangeLifetime = (config->jitterMax.lifetime - minLifetime) * (1.0f / 2147483648.0f);

        SetAngles(&local, config->yaw, config->pitch, config->roll);
        SetVec3(Row(&local, 3), 0.0f, 0.0f, 0.0f);
        ScaleMatrix(&world, &local, &config->scale);
        AddVec3(&world.row[3], &world.row[3], &config->pos);
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&world, &world, space);

        start = 0;
        firstRow = start / width;
        firstColumn = start % width;
        halfColumns = (float)(columns - 1) * 0.5f;
        cell.z = 0.0f;
        {
            GCS_EntitySpawner *spawner = first;
            GCS_EntitySpawner *end = first + added;
            int row;

            for (row = firstRow; row < rows && spawner != end; row++) {
                int column;

                cell.y = (float)row - 2.5f;
                for (column = firstColumn; column < columns; column++) {
                    unsigned int place = columns - column - 1;
                    int index, type;
                    const void *area;
                    const void *behaviour;
                    float noiseY, noiseZ, noiseDelay, noiseLifetime;
                    float delay, lifetime;

                    cell.x = (float)column - halfColumns;
                    if (IsVisible(text, place, row)) {
                        if (spawner == end) {
                            break;
                        }
                        index = spawner - first;
                        type = config->type;
                        area = config->area;
                        behaviour = config->behaviour;
                        noiseY = (float)rand();
                        noiseZ = (float)rand();
                        noiseDelay = (float)rand();
                        noiseLifetime = (float)rand();
                        offset.x = minX + rangeX * noise;
                        offset.y = minY + rangeY * noiseY;
                        offset.z = minZ + rangeZ * noiseZ;
                        delay = (config->delay + (minDelay + rangeDelay * noiseDelay)) * config->delayScale;
                        lifetime = (config->lifetime + (minLifetime + rangeLifetime * noiseLifetime)) * config->lifetimeScale;
                        noise = noiseLifetime;

                        spawner->wave = config;
                        spawner->flags = 0;
                        spawner->reward = -1;
                        spawner->index = index;
                        spawner->count = count;
                        spawner->type = type;
                        spawner->delay = delay;
                        spawner->lifetime = lifetime;
                        spawner->area = area;
                        spawner->behaviour = behaviour;
                        AddVec3(&spawner->pos, &cell, &offset);
                        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&spawner->pos, &world, &spawner->pos);
                        spawner++;
                    }
                }
            }
        }

        for (i = 0; i < count; i++) {
            if (columns <= config->formation->columns) {
                fits = g_gcs.numSpawners + count <= 0x800;
            }
        }

        g_gcs.numSpawners = total;
    }
}
