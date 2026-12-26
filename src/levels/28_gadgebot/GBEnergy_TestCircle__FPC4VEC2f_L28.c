/* GBEnergy_TestCircle__FPC4VEC2f -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a circle on the ground touches the energy barrier: one of the
 * bolts that join two neighbouring gadget bots, or one of the registered
 * targets, each of which brings its own test. There is nothing to touch while
 * no barrier exists.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    struct GBEnergyContent *content; /* 0x58 */
} Moby;

typedef struct GBEnergyTarget {
    Moby *moby;                     /* 0x00 */
    int (*check)(Moby *moby, const VEC2 *center, float radius);   /* 0x04 */
} GBEnergyTarget;

typedef struct GBEnergyContent {
    Moby *bots[4];                  /* 0x000 */
    char pad_010[0x218];
    GBEnergyTarget targets[4];      /* 0x228 */
    unsigned int targetCount;       /* 0x248 */
    int sounds[3];                  /* 0x24C */
    unsigned char boltState[4];     /* 0x258: 3 = the bolt from this bot to the next one burns */
} GBEnergyContent;

/* The live barrier. */
extern Moby *D_L28_00204E4C;

extern int GBEnergy_TestCircle__FPC4VEC2N20f(const VEC2 *delta, const VEC2 *start, const VEC2 *center, float radius);

static __inline__ void Ground(VEC2 *out, const VEC3 *pos)
{
    out->x = pos->x;
    out->y = pos->z;
}

static __inline__ void GroundDelta(VEC2 *out, const VEC3 *to, const VEC3 *from)
{
    out->x = to->x - from->x;
    out->y = to->z - from->z;
}

int GBEnergy_TestCircle__FPC4VEC2f(const VEC2 *center, float radius)
{
    GBEnergyContent *content;
    unsigned int bolt;
    unsigned int target;

    if (D_L28_00204E4C == 0) {
        return 0;
    }
    content = D_L28_00204E4C->content;

    for (bolt = 0; bolt < 3; bolt++) {
        if (content->boltState[bolt] == 3) {
            VEC2 delta;
            VEC2 start;
            Moby *bot = content->bots[bolt];
            Moby *next = content->bots[bolt + 1 > 2 ? 0 : bolt + 1];

            GroundDelta(&delta, &next->pos, &bot->pos);
            Ground(&start, &bot->pos);
            if (GBEnergy_TestCircle__FPC4VEC2N20f(&delta, &start, center, radius)) {
                return 1;
            }
        }
    }

    for (target = 0; target < content->targetCount; target++) {
        if (content->targets[target].check(content->targets[target].moby, center, radius)) {
            return 1;
        }
    }
    return 0;
}
