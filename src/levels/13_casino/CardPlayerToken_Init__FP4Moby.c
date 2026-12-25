/* CardPlayerToken_Init__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands the token to each of its four players and gives the first one the turn.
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

extern void CasinoTourist_SetCardPlayerToken__FP4MobyT0(Moby *tourist, Moby *token);

int CardPlayerToken_Init__FP4Moby(Moby *self)
{
    CardPlayerToken *token = self->state;
    Moby **players = self->players;
    int i;

    for (i = 0; i < 4; i++) {
        if (players[i] != 0) {
            CasinoTourist_SetCardPlayerToken__FP4MobyT0(players[i], self);
        }
    }
    token->current = 0;
    return 1;
}
