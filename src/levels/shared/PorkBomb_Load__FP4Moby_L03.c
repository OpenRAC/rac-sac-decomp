/* PorkBomb_Load__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a pork bomb and, when one was free, records its owner in its state.
 * Returns the bomb.
 */

typedef struct Moby Moby;

typedef struct PorkBombState {
    Moby *owner;                /* 0x00 */
} PorkBombState;

struct Moby {
    char pad_00[0x58];
    PorkBombState *state;       /* 0x58 */
};

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix, unsigned char flags);

Moby *PorkBomb_Load__FP4Moby(Moby *self)
{
    Moby *bomb = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x7BFCA224, 0x7BFCA224, 0, 0);

    if (bomb != 0) {
        bomb->state->owner = self;
    }
    return bomb;
}
