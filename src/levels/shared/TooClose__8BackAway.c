/* TooClose__8BackAway -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the target is within the configured distance; with no distance
 * set it always counts as too close.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct BackAwayConfig {
    char pad_00[0xC];
    float distance;                         /* 0x0C */
} BackAwayConfig;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct BackAway {
    int unk_00;
    StateMachine *machine;                  /* 0x04 */
    char pad_08[8];
    const BackAwayConfig *config;           /* 0x10 */
} BackAway;

extern float ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);

int TooClose__8BackAway(BackAway *self)
{
    int close = 0;

    if (self->config->distance == 0.0f
        || ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(0, &self->machine->moby->pos) < self->config->distance * self->config->distance) {
        close = 1;
    }
    return close;
}
