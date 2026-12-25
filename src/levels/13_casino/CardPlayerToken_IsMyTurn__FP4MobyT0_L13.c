/* CardPlayerToken_IsMyTurn__FP4MobyT0 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the given player holds the turn.
 */

typedef struct Moby Moby;

typedef struct CardPlayerToken {
    unsigned int current;      /* 0x00 */
} CardPlayerToken;

struct Moby {
    char pad_00[0x54];
    Moby **players;            /* 0x54 */
    CardPlayerToken *state;    /* 0x58 */
};

static __inline__ Moby **At(Moby **list, unsigned int index)
{
    return &list[index];
}

int CardPlayerToken_IsMyTurn__FP4MobyT0(Moby *self, Moby *player)
{
    CardPlayerToken *token = self->state;

    return *At(self->players, token->current) == player;
}
