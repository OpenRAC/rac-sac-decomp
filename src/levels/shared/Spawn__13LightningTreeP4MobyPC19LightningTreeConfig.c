/* Spawn__13LightningTreeP4MobyPC19LightningTreeConfig -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a lightning tree on a moby: picks its lifetime at random within the
 * range of its settings and grows its branches.
 */

struct Moby;

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*call)(void *self, struct Moby *moby); /* 0x04 */
} VirtualEntry;

typedef struct LightningTreeConfig {
    unsigned int minTime;           /* 0x00 */
    unsigned int maxTime;           /* 0x04 */
} LightningTreeConfig;

typedef struct LightningTree {
    char pad_00[8];
    const VirtualEntry *vtable;     /* 0x08 */
    const LightningTreeConfig *config; /* 0x0C */
    int field_10;                   /* 0x10 */
    int field_14;                   /* 0x14 */
    char pad_18[0x78];
    unsigned int timer;             /* 0x90 */
    struct Moby *moby;              /* 0x94 */
} LightningTree;

extern int rand(void);
extern void CalculateBranches__13LightningTree(LightningTree *self);

#define CALL_VIRTUAL(object, entry, moby)                                        \
    ((object)->vtable[entry].call((char *)(object) + (object)->vtable[entry].delta, moby))

static __inline__ float RandomFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * RandomFloat();
}

void Spawn__13LightningTreeP4MobyPC19LightningTreeConfig(LightningTree *self, struct Moby *moby,
                                                         const LightningTreeConfig *config)
{
    self->config = config;
    self->moby = moby;
    self->timer = (unsigned int)RandomRange((float)config->minTime, (float)config->maxTime);
    CALL_VIRTUAL(self, 3, moby);
    CalculateBranches__13LightningTree(self);
    self->field_10 = 0;
    self->field_14 = 0x8000;
}
