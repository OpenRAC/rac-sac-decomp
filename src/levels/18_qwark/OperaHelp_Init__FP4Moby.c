/* OperaHelp_Init__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the opera help object and resets its timers. Returns 1.
 */

typedef struct OperaHelpState {
    int shownHelp;                  /* 0x00 */
    float timeSinceHit;             /* 0x04 */
    float delay;                    /* 0x08 */
    float timer;                    /* 0x0C */
} OperaHelpState;

typedef struct Moby {
    char pad_00[0x58];
    OperaHelpState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

/* The holder of the help object of the level. */
typedef struct MobyRef {
    Moby *moby;                     /* 0x00 */
} MobyRef;

extern MobyRef D_L18_00214248;

int OperaHelp_Init__FP4Moby(Moby *self)
{
    OperaHelpState *state = self->state;

    D_L18_00214248.moby = self;
    state->shownHelp = -1;
    state->timeSinceHit = 0.0f;
    state->delay = 15.0f;
    state->timer = 0.0f;
    return 1;
}
