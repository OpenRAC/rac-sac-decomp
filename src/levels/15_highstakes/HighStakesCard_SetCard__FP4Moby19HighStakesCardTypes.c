/* HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the type of a card; types 5 and 15 are replaced by the type before them.
 */

typedef struct HighStakesCardState {
    char pad_00[8];
    int type;                               /* 0x08 */
} HighStakesCardState;

typedef struct Moby {
    char pad_00[0x58];
    HighStakesCardState *state;             /* 0x58 */
} Moby;

void HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(Moby *self, int type)
{
    HighStakesCardState *state = self->state;

    while (type == 5 || type == 15)
        type--;
    state->type = type;
}
