/* CardPlayerToken_TurnDone__FP4MobyT0 -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the turn of the given player on to the next player present.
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

static __inline__ void Wrap(unsigned int *value, const unsigned int *first, const unsigned int *last)
{
    if (*value > *last) {
        *value = *first;
    }
}

static __inline__ void Advance(unsigned int *index, unsigned int first, unsigned int last)
{
    (*index)++;
    Wrap(index, &first, &last);
}

void CardPlayerToken_TurnDone__FP4MobyT0(Moby *self, Moby *player)
{
    Moby **players = self->players;
    CardPlayerToken *token = self->state;

    if (*At(players, token->current) == player) {
        do {
            Advance(&token->current, 0, 3);
        } while (*At(players, token->current) == 0);
    }
}
