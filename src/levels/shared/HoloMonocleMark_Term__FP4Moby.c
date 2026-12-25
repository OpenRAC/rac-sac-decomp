/* HoloMonocleMark_Term__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the mark's effect off the moby it was attached to.
 * The result of the detaching call is dropped.
 */

typedef struct MarkState {
    char pad_00[0x14];
    struct Moby *target;            /* 0x14 */
} MarkState;

typedef struct Moby {
    char pad_00[0x58];
    MarkState *state;               /* 0x58 */
} Moby;

extern int DetachEffect__14EffectCallbackP4Moby(void *self, Moby *moby);

void HoloMonocleMark_Term__FP4Moby(Moby *self)
{
    MarkState *state = self->state;

    DetachEffect__14EffectCallbackP4Moby(state, state->target);
}
