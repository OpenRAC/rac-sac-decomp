/* CanActivate2__22CasinoTouristPlayCards -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the tourist play a card when it is his turn, or when he has no card
 * game token to wait for.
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

extern int CardPlayerToken_IsMyTurn__FP4MobyT0(Moby *token, Moby *player);

int CanActivate2__22CasinoTouristPlayCards(CasinoTouristPlayCards *self)
{
    Moby *moby = self->machine->moby;
    Moby *token = moby->content->cardPlayerToken;
    int ready = 0;

    if (token == 0 || CardPlayerToken_IsMyTurn__FP4MobyT0(token, moby))
        ready = 1;
    return ready;
}
