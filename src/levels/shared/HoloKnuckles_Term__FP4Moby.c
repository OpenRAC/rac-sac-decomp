/* HoloKnuckles_Term__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the moby held in the second word of the gadget's state, when there is one.
 */

typedef struct Moby Moby;

typedef struct HoloKnucklesState {
    char pad_00[4];
    Moby *effect;                   /* 0x04 */
} HoloKnucklesState;

struct Moby {
    char pad_00[0x58];
    HoloKnucklesState *state;       /* 0x58 */
};

extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int immediate);

void HoloKnuckles_Term__FP4Moby(Moby *moby)
{
    Moby *effect = moby->state->effect;

    if (effect != 0) {
        MOBY_DestroyMobyCompletely__FP4Mobyb(effect, 1);
    }
}
