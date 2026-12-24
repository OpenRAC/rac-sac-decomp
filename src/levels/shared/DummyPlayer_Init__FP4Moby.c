/* DummyPlayer_Init__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Activates the player that a dummy stands for if this is its continue point,
 * unless the dummy's parameters forbid it.
 */

struct PLAYER;

typedef struct DummyPlayerParams {
    char pad_00[4];
    unsigned char inactive;         /* 0x04 */
} DummyPlayerParams;

typedef struct DummyPlayerState {
    struct PLAYER *player;          /* 0x00 */
} DummyPlayerState;

typedef struct Moby {
    char pad_00[0x54];
    DummyPlayerParams *params;      /* 0x54 */
    DummyPlayerState *state;        /* 0x58 */
} Moby;

extern void PLAYER_ActivateIfContinePoint__FP6PLAYER(struct PLAYER *player);

int DummyPlayer_Init__FP4Moby(Moby *self)
{
    DummyPlayerState *state = self->state;

    if (self->params->inactive == 0)
        PLAYER_ActivateIfContinePoint__FP6PLAYER(state->player);
    return 1;
}
