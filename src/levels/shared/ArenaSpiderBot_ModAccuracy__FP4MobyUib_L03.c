/* ArenaSpiderBot_ModAccuracy__FP4MobyUib -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises or lowers the accuracy of the spider bot by a step from one of two
 * tables, one for each direction.
 */

typedef struct SpiderBotState {
    char pad_00[0x48];
    float accuracy;                 /* 0x48 */
} SpiderBotState;

typedef struct Moby {
    char pad_00[0x58];
    SpiderBotState *state;          /* 0x58 */
} Moby;

extern const float D_L03_002D5EF0[];
extern const float D_L03_002D5F00[];

void ArenaSpiderBot_ModAccuracy__FP4MobyUib(Moby *self, unsigned int index, int raise)
{
    SpiderBotState *state = self->state;

    if (raise)
        state->accuracy += D_L03_002D5EF0[index];
    else
        state->accuracy -= D_L03_002D5F00[index];
}
