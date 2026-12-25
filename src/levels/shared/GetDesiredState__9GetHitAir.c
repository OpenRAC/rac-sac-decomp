/* GetDesiredState__9GetHitAir -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes on to the fall state after the first third of the hit animation, else stays
 * in this state.
 */

typedef struct Moby Moby;

typedef struct State {
    int unk_00;                     /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x89C];
    float unk_B00;                  /* 0xB00 */
    char pad_B04[0x94];
    State fall;                     /* 0xB98 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

State *GetDesiredState__9GetHitAir(State *self)
{
    PLAYER *player = self->machine->player;

    if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) > 1.0f / 3.0f) {
        player->unk_B00 = 2.0f;
        return &player->fall;
    }
    return self;
}
