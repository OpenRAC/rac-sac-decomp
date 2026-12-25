/* Spawn__11MobyShockedP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthbT1 -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the shock effect on a moby: keeps the damage it carries, counts the bones
 * it may run over and places its points.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct MobyShockedConfig {
    int duration;                           /* 0x00 */
    float width;                            /* 0x04 */
    float widthNoise;                       /* 0x08 */
    float radius;                           /* 0x0C */
    int intervalMin;                        /* 0x10 */
    int intervalMax;                        /* 0x14 */
    unsigned int color;                     /* 0x18 */
    const int *bones;                       /* 0x1C, ends with -1, or none */
} MobyShockedConfig;

typedef struct ShockPoint {
    VEC3 pos;                               /* 0x00 */
    unsigned int bone;                      /* 0x0C */
    float along;                            /* 0x10, place between the parent bone and the bone */
    float sparkTime;                        /* 0x14 */
} ShockPoint;

struct MobyShocked;

typedef struct MobyShockedVtbl {
    char pad_00[0x18];
    short startDelta;                       /* 0x18 */
    short startIndex;
    int (*start)(void *self, Moby *moby);   /* 0x1C */
} MobyShockedVtbl;

typedef struct MobyShocked {
    int unk_00;
    int unk_04;
    const struct MobyShockedVtbl *vtable;   /* 0x08 */
    const MobyShockedConfig *config;        /* 0x0C */
    ShockPoint points[7];                   /* 0x10 */
    int interval;                           /* 0xB8 */
    int boneCount;                          /* 0xBC */
    unsigned int texOffset;                 /* 0xC0 */
    unsigned char sparks;                   /* 0xC4 */
    int time;                               /* 0xC8 */
    Moby *moby;                             /* 0xCC */
    Moby *source;                           /* 0xD0 */
    float damage;                           /* 0xD4 */
    int strength;                           /* 0xD8 */
    unsigned int damageFlags;               /* 0xDC */
    struct PLAYER *player;                  /* 0xE0 */
} MobyShocked;

extern int rand(void);
extern unsigned int MOBY_GetBoneCount__FPC4Moby(const Moby *moby);
extern void RandomizePoints__11MobyShocked(MobyShocked *self);

static __inline__ int RandomBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandomInterval(int low, int high)
{
    return low + RandomBelow(high - low);
}

void Spawn__11MobyShockedP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthbT1(MobyShocked *self, Moby *moby, const MobyShockedConfig *config, float damage, unsigned int damageFlags, struct PLAYER *player, int strength, int sparks, Moby *source)
{
    self->config = config;
    self->moby = moby;
    self->time = config->duration;
    self->interval = RandomInterval(config->intervalMin, config->intervalMax);
    self->damage = damage;
    self->strength = strength;
    self->player = player;
    self->damageFlags = damageFlags;
    self->sparks = sparks;
    self->source = source;
    if (!self->vtable->start((char *)self + self->vtable->startDelta, moby)) {
        self->moby = 0;
        return;
    }
    if (config->bones == 0) {
        self->boneCount = MOBY_GetBoneCount__FPC4Moby(moby);
    } else {
        self->boneCount = 0;
        while (config->bones[self->boneCount] != -1) {
            self->boneCount++;
        }
    }
    RandomizePoints__11MobyShocked(self);
}
