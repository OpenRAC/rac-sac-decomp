/* RandomizePoints__11MobyShocked -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts every point of the arc at a random place of a random bone, taken from the
 * configured list when there is one.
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

static __inline__ int RandomBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

void RandomizePoints__11MobyShocked(MobyShocked *self)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (self->config->bones == 0) {
            self->points[i].bone = RandomBelow(self->boneCount);
        } else {
            int index = RandomBelow(self->boneCount);

            self->points[i].bone = self->config->bones[index];
        }
        self->points[i].along = rand() * 4.65661287e-10f;
        self->points[i].sparkTime = 0.0f;
    }
}
