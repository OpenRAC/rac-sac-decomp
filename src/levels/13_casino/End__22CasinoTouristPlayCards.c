/* End__22CasinoTouristPlayCards -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the turn on to the next card player, if the tourist is in a game.
 */

typedef struct CasinoTouristContent {
    char pad_00[0x178];
    struct Moby *cardPlayerToken;           /* 0x178 */
} CasinoTouristContent;

typedef struct Moby {
    char pad_00[0x58];
    CasinoTouristContent *content;          /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct CasinoTouristPlayCards {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} CasinoTouristPlayCards;

extern void CardPlayerToken_TurnDone__FP4MobyT0(Moby *token, Moby *player);

void End__22CasinoTouristPlayCards(CasinoTouristPlayCards *self)
{
    Moby *moby = self->machine->moby;
    Moby *token = moby->content->cardPlayerToken;

    if (token != 0)
        CardPlayerToken_TurnDone__FP4MobyT0(token, moby);
}
