/* SlowMotionDamage__17ArenaStateMachineff -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts or extends the slow motion of an arena enemy: the slowest rate
 * wins, the times add up to nine seconds at most.
 */

typedef struct Moby Moby;
typedef struct TimeWarpConfig TimeWarpConfig;

typedef struct SlowMotion {
    unsigned char active;           /* 0x00 */
    char pad_01[7];
    float rate;                     /* 0x08 */
    float field_0C;                 /* 0x0C */
    float time;                     /* 0x10 */
} SlowMotion;

typedef struct ArenaStateMachine {
    void *first;                    /* 0x00 */
    void *current;                  /* 0x04 */
    void *previous;                 /* 0x08 */
    void *owner;                    /* 0x0C */
    Moby *moby;                     /* 0x10 */
    SlowMotion slowMotion;          /* 0x14 */
} ArenaStateMachine;

extern const TimeWarpConfig D_L03_002D8FF8;

extern void TimeWarped_Spawn__FP4MobyPC14TimeWarpConfig(Moby *moby, const TimeWarpConfig *config);

void SlowMotionDamage__17ArenaStateMachineff(ArenaStateMachine *self, float rate, float time)
{
    if (!self->slowMotion.active || rate < self->slowMotion.rate) {
        self->slowMotion.rate = rate;
    }
    self->slowMotion.active = 1;
    self->slowMotion.time += time;
    if (self->slowMotion.time > 9.0f) {
        self->slowMotion.time = 9.0f;
    }
    TimeWarped_Spawn__FP4MobyPC14TimeWarpConfig(self->moby, &D_L03_002D8FF8);
}
