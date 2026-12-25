/* GetFireEndSubState__16StrafeController -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random delay until the next shot and returns the state that follows
 * firing: moving when the enemy has to get back on screen, waiting otherwise.
 */

typedef struct StrafeConfig {
    char pad_00[0x60];
    int minFireDelay;                   /* 0x60 */
    int maxFireDelay;                   /* 0x64 */
} StrafeConfig;

typedef struct StrafeController {
    char pad_00[0xC];
    struct State *moveState;            /* 0x0C */
    struct State *waitState;            /* 0x10 */
    char pad_14[0x1C];
    int fireTimer;                      /* 0x30 */
    char pad_34[0x8];
    const StrafeConfig *config;         /* 0x3C */
} StrafeController;

extern int rand(void);
extern int MoveIntoFrustum__16StrafeController(StrafeController *self);

static __inline__ int RandomBelow(int range)
{
    if (range != 0) {
        return rand() % range;
    }
    return 0;
}

static __inline__ int RandomIn(int min, int max)
{
    return min + RandomBelow(max - min);
}

struct State *GetFireEndSubState__16StrafeController(StrafeController *self)
{
    self->fireTimer = RandomIn(self->config->minFireDelay, self->config->maxFireDelay);
    if (MoveIntoFrustum__16StrafeController(self)) {
        return self->moveState;
    }
    return self->waitState;
}
