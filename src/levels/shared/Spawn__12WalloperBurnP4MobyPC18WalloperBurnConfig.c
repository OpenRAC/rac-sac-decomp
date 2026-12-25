/* Spawn__12WalloperBurnP4MobyPC18WalloperBurnConfig -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches the burn effect to an object with a configuration, ends the effect
 * when it cannot be attached, and restarts both emission timers.
 */

typedef struct Moby Moby;
typedef struct WalloperBurn WalloperBurn;

typedef struct WalloperBurnConfig {
    int duration;                           /* 0x00 */
} WalloperBurnConfig;

typedef struct BurnVTable {
    char pad_00[0x10];
    short killDelta;                        /* 0x10 */
    short killIndex;
    void (*kill)(void *self, Moby *moby);   /* 0x14 */
    short attachDelta;                      /* 0x18 */
    short attachIndex;
    int (*attach)(void *self, Moby *moby);  /* 0x1C */
} BurnVTable;

struct WalloperBurn {
    char pad_00[8];
    const BurnVTable *vtable;               /* 0x08 */
    const WalloperBurnConfig *config;       /* 0x0C */
    float smokeTime;                        /* 0x10 */
    float fireTime;                         /* 0x14 */
    int timeLeft;                           /* 0x18 */
    Moby *moby;                             /* 0x1C */
};

void Spawn__12WalloperBurnP4MobyPC18WalloperBurnConfig(WalloperBurn *self, Moby *moby, const WalloperBurnConfig *config)
{
    self->moby = moby;
    self->config = config;
    self->timeLeft = config->duration;
    if (!self->vtable->attach((char *)self + self->vtable->attachDelta, moby)) {
        self->vtable->kill((char *)self + self->vtable->killDelta, moby);
    }
    self->smokeTime = 0.0f;
    self->fireTime = 0.0f;
}
