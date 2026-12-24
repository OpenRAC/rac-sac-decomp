/* Spawn__8TimeWarpP4MobyPC14TimeWarpConfig -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the time warp on a moby for the time of its configuration. When it
 * cannot start it ends with the next frame.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
    unsigned int blendColor;        /* 0x68 */
} Moby;

typedef struct TimeWarpVtbl {
    char pad_00[0x10];
    short endDelta;                 /* 0x10 */
    short endIndex;
    void (*end)(void *self, struct Moby *moby);         /* 0x14 */
    short startDelta;               /* 0x18 */
    short startIndex;
    int (*start)(void *self, struct Moby *moby);        /* 0x1C */
    short killDelta;                /* 0x20 */
    short killIndex;
    void (*kill)(void *self, struct Moby *moby);        /* 0x24 */
} TimeWarpVtbl;

typedef struct TimeWarpConfig {
    int frames;                     /* 0x00 */
} TimeWarpConfig;

typedef struct TimeWarp {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const struct TimeWarpVtbl *vtbl;    /* 0x08 */
    const TimeWarpConfig *config;   /* 0x0C */
    float field_10;                 /* 0x10 */
    float field_14;                 /* 0x14 */
    int frames;                     /* 0x18 */
    struct Moby *moby;              /* 0x1C */
} TimeWarp;

void Spawn__8TimeWarpP4MobyPC14TimeWarpConfig(TimeWarp *self, Moby *moby, const TimeWarpConfig *config)
{
    if (!self->vtbl->start((char *)self + self->vtbl->startDelta, moby)) {
        self->frames = 1;
    } else {
        self->moby = moby;
        moby->blendColor = 0xFFFFFFFF;
        moby->flags |= 0x40;
        self->config = config;
        self->frames = config->frames;
        self->field_10 = 0.0f;
        self->field_14 = 0.0f;
    }
}
