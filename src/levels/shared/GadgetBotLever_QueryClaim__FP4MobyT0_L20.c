/* GadgetBotLever_QueryClaim__FP4MobyT0 -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the lever is idle and not yet claimed.
 */

typedef struct Moby Moby;

typedef struct LeverState {
    int pulled;                     /* 0x00 */
    char pad_04[0x18];
    Moby *claimer;                  /* 0x1C */
} LeverState;

typedef struct LeverParams {
    unsigned char toggle;           /* 0x00 */
} LeverParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    LeverParams *params;            /* 0x54 */
    LeverState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
};

int GadgetBotLever_QueryClaim__FP4MobyT0(Moby *self, Moby *claimer)
{
    LeverState *state = self->state;

    if (self->mode == 0)
        return state->claimer == 0;
    return 0;
}
