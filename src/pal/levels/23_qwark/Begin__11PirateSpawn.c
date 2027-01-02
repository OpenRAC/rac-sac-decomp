/* Begin__11PirateSpawn -- 320 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the spawn state of a pirate: blends to one of two spawn animations
 * and prepares the move from the current position to a point ahead of it.
 * The number of animations is copied before the random number is drawn, and the
 * retail code holds both copies.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                       /* 0x20 */
    float pad_2C;
    VEC3 pos;                           /* 0x30 */
} Moby;

typedef struct PirateSpawnData {
    float time;                         /* 0x00 */
    float rate;                         /* 0x04 */
    VEC3 start;                         /* 0x08 */
    VEC3 end;                           /* 0x14 */
} PirateSpawnData;

typedef struct StateContext {
    char pad_00[0xC];
    PirateSpawnData *data;              /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateContext;

typedef struct PirateSpawnConfig {
    float distance;                     /* 0x00 */
} PirateSpawnConfig;

typedef struct PirateSpawn {
    int field_00;
    StateContext *context;              /* 0x04 */
    int field_08;
    const PirateSpawnConfig *config;    /* 0x0C */
} PirateSpawn;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);

/* A random number below the given range, which comes by reference. */
static __inline__ int RandomInt(const int *range)
{
    int limit = *range;

    return rand() % limit;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

void Begin__11PirateSpawn(PirateSpawn *self)
{
    PirateSpawnData *data = self->context->data;
    Moby *moby = self->context->moby;
    int animCount = 2;
    int anim = RandomInt(&animCount) + 8;
    float frames;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.125f, 0, 1, 0.0f);
    data->time = 0.0f;
    frames = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, anim) * 25.0f;
    data->rate = 1.0f / frames;
    CopyVec3(&data->start, &moby->pos);
    AddScaled(&data->end, &data->start, &moby->forward, self->config->distance);
}
