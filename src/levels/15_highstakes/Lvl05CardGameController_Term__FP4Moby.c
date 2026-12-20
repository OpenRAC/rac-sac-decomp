/* Lvl05CardGameController_Term__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the four positional sounds held by this object's card-game state.
 */

struct CardGameState {
    char pad00[0x17C];        /* 0x00 */
    unsigned int sound0;      /* 0x17C */
    unsigned int sound1;      /* 0x180 */
    unsigned int sound2;      /* 0x184 */
    unsigned int sound3;      /* 0x188 */
};

struct Moby {
    char pad00[0x58];                 /* 0x00 */
    struct CardGameState *state;      /* 0x58 */
};

extern void SOUND_StopPositionalSound__FUib(unsigned int sound, int flag);

void Lvl05CardGameController_Term__FP4Moby(struct Moby *self)
{
    struct CardGameState *state = self->state;

    SOUND_StopPositionalSound__FUib(state->sound0, 1);
    SOUND_StopPositionalSound__FUib(state->sound1, 1);
    SOUND_StopPositionalSound__FUib(state->sound2, 1);
    SOUND_StopPositionalSound__FUib(state->sound3, 1);
}
