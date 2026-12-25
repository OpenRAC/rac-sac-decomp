/* GCSCORVETTE_LauncherSpawn__FP20GCSCORVETTE_LauncherPC14GCS_WaveConfigPC4VEC3N22PC8MATRIX43i -- 1420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a corvette's launcher emit the enemies of a wave that are due this frame,
 * each at a random place in the launcher's box and with its own place in the
 * formation. Returns 0 once the whole wave has been launched.
 *
 * The first word of the weapon parameters is copied and then replaced, and the size
 * of the formation is kept in two variables, as the retail code keeps two copies of
 * it. The last random number of one enemy is used again as the first of the next.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSCORVETTE_Launcher {
    int unk_00;
    float timer;                            /* 0x04, frames to the next launch */
    int count;                              /* 0x08 */
    int total;                              /* 0x0C */
} GCSCORVETTE_Launcher;

typedef struct WaveFormation {
    int columns;                            /* 0x00 */
    int rows;                               /* 0x04 */
} WaveFormation;

/* Where an enemy is launched and how fast the launcher moves. */
typedef struct WaveLaunch {
    int unk_00;
    VEC3 pos;                               /* 0x04 */
    VEC3 velocity;                          /* 0x10 */
} WaveLaunch;

typedef struct WaveWeapon {
    const WaveLaunch *launch;               /* 0x00 */
    int unk_04;
    int unk_08;
} WaveWeapon;

/* One end of the range of the random variations. */
typedef struct WaveVariation {
    VEC3 offset;                            /* 0x00 */
    float interval;                         /* 0x0C */
    float delay;                            /* 0x10 */
} WaveVariation;

typedef struct GCS_WaveConfig {
    int mode;                               /* 0x00 */
    const WaveFormation *formation;         /* 0x04 */
    char pad_08[8];
    int index;                              /* 0x10 */
    VEC3 pos;                               /* 0x14 */
    char pad_20[4];
    float delay;                            /* 0x24 */
    const WaveWeapon *weapon;               /* 0x28 */
    const void *behaviour;                  /* 0x2C */
    char pad_30[4];
    WaveVariation min;                      /* 0x34 */
    char pad_48[0xC];
    WaveVariation max;                      /* 0x54 */
    char pad_68[8];
    VEC3 angles;                            /* 0x70 */
    VEC3 scale;                             /* 0x7C */
    float intervalScale;                    /* 0x88 */
    float delayScale;                       /* 0x8C */
    float interval;                         /* 0x90 */
} GCS_WaveConfig;

typedef struct GCS_EntitySpawner {
    const GCS_WaveConfig *config;           /* 0x00 */
    int unk_04;
    int unk_08;
    int slot;                               /* 0x0C */
    int slotCount;                          /* 0x10 */
    int index;                              /* 0x14 */
    VEC3 pos;                               /* 0x18 */
    float wait;                             /* 0x24 */
    float delay;                            /* 0x28 */
    const WaveWeapon *weapon;               /* 0x2C */
    const void *behaviour;                  /* 0x30 */
} GCS_EntitySpawner;

extern const MATRIX43 D_L24_003A3078;

extern int rand(void);
extern void VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(VEC3 *right, VEC3 *up, VEC3 *forward, float yaw, float pitch, float roll);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void GCS_EntityEmit__FPC17GCS_EntitySpawner(const GCS_EntitySpawner *spawner);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static __inline__ void Scale(MATRIX43 *out, const MATRIX43 *in, const VEC3 *scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale->x, scale->y, scale->z);
}

/* Places the formation as the wave says, then carries it through the given matrix. */
static __inline__ void BuildWorldMatrix(MATRIX43 *out, MATRIX43 *rotation, const GCS_WaveConfig *config, const MATRIX43 *space)
{
    VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(&rotation->row[0], &rotation->row[1], &rotation->row[2],
        config->angles.x, config->angles.y, config->angles.z);
    Set(&rotation->row[3], 0.0f, 0.0f, 0.0f);
    Scale(out, rotation, &config->scale);
    Add(&out->row[3], &out->row[3], &config->pos);
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(out, out, space);
}

int GCSCORVETTE_LauncherSpawn__FP20GCSCORVETTE_LauncherPC14GCS_WaveConfigPC4VEC3N22PC8MATRIX43i(
    GCSCORVETTE_Launcher *self, const GCS_WaveConfig *config, const VEC3 *velocity,
    const VEC3 *center, const VEC3 *extent, const MATRIX43 *matrix, int owner)
{
    MATRIX43 rotation;
    MATRIX43 world;
    float minX, minY, minZ, minInterval, minDelay;
    float stepX, stepY, stepZ, stepInterval, stepDelay;
    float boxMinX, boxStepX;
    float boxMinY, boxStepY;
    float boxMinZ, boxStepZ;
    int columns, rows, slotCount, period;
    float random;
    float interval;

    if (self->count == self->total) {
        return 0;
    }
    self->timer -= 1.0f;
    if (self->timer > 0.0f) {
        return 1;
    }

    minX = config->min.offset.x;
    stepX = (config->max.offset.x - minX) * (1.0f / 2147483648.0f);
    minY = config->min.offset.y;
    stepY = (config->max.offset.y - minY) * (1.0f / 2147483648.0f);
    minZ = config->min.offset.z;
    stepZ = (config->max.offset.z - minZ) * (1.0f / 2147483648.0f);
    minInterval = config->min.interval;
    stepInterval = (config->max.interval - minInterval) * (1.0f / 2147483648.0f);
    minDelay = config->min.delay;
    stepDelay = (config->max.delay - minDelay) * (1.0f / 2147483648.0f);
    boxMinX = center->x - extent->x;
    boxStepX = extent->x * (2.0f / 2147483648.0f);
    boxMinY = center->y - extent->y;
    boxStepY = extent->y * (2.0f / 2147483648.0f);
    boxMinZ = center->z - extent->z;
    boxStepZ = extent->z * (2.0f / 2147483648.0f);

    BuildWorldMatrix(&world, &rotation, config, &D_L24_003A3078);

    columns = config->formation->columns;
    rows = config->formation->rows;
    slotCount = columns * rows;
    period = columns * rows;
    random = rand();
    for (;;) {
        GCS_EntitySpawner spawner;
        VEC3 place;
        VEC3 offset;
        VEC3 local;
        VEC3 pos;
        WaveLaunch launch;
        WaveWeapon weapon;
        float randomY, randomZ, randomInterval, randomDelay;
        float randomBoxX, randomBoxY, randomBoxZ;
        float delay;
        int slot = self->count % period;

        Set(&place, slot % columns - (columns - 1) * 0.5f, slot / columns - (rows - 1) * 0.5f, 0.0f);

        randomY = rand();
        randomZ = rand();
        randomInterval = rand();
        randomDelay = rand();
        randomBoxX = rand();
        randomBoxY = rand();
        randomBoxZ = rand();
        offset.x = minX + stepX * random;
        offset.y = minY + stepY * randomY;
        offset.z = minZ + stepZ * randomZ;
        interval = (minInterval + stepInterval * randomInterval + config->interval) * config->intervalScale;
        delay = (config->delay + (minDelay + stepDelay * randomDelay)) * config->delayScale;
        local.x = boxMinX + boxStepX * randomBoxX;
        local.y = boxMinY + boxStepY * randomBoxY;
        local.z = boxMinZ + boxStepZ * randomBoxZ;
        random = randomBoxZ;
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&pos, matrix, &local);

        launch.unk_00 = 0;
        launch.pos = pos;
        launch.velocity = *velocity;
        weapon = *config->weapon;
        weapon.launch = &launch;

        spawner.config = config;
        spawner.unk_04 = owner;
        spawner.unk_08 = -1;
        spawner.slot = slot;
        spawner.slotCount = slotCount;
        spawner.index = config->index;
        spawner.wait = 0.0f;
        spawner.delay = delay;
        spawner.weapon = &weapon;
        spawner.behaviour = config->behaviour;
        Add(&spawner.pos, &place, &offset);
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&spawner.pos, &world, &spawner.pos);
        GCS_EntityEmit__FPC17GCS_EntitySpawner(&spawner);

        self->count++;
        if (self->count == self->total) {
            break;
        }
        self->timer += interval;
        if (self->timer > 0.0f) {
            break;
        }
    }
    return 1;
}
