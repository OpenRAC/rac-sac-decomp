/* DummyPlayer_FixLinks__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the link to the moby the dummy player stands for, then builds and
 * initialises the player with that moby, or with the dummy itself.
 */

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;
struct PLR_VTABLE;

typedef struct MobyLink {
    Moby *moby;                 /* 0x00 */
} MobyLink;

typedef struct DummyPlayerParams {
    MobyLink link;              /* 0x00 */
} DummyPlayerParams;

typedef struct DummyPlayerState {
    PLAYER *player;             /* 0x00 */
    char playerData[4];         /* 0x04: the player is built in place */
} DummyPlayerState;

struct Moby {
    char pad_00[0x54];
    DummyPlayerParams *params;  /* 0x54 */
    DummyPlayerState *state;    /* 0x58 */
};

extern const char D_L04_00289540[];
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern PLAYER *__6PLAYER(PLAYER *self);
extern void PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(PLAYER *self, const struct PLR_VTABLE *vtable, Moby *moby);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ PLAYER *Construct(void *memory)
{
    PLAYER *player = memory;

    if (player != 0)
        __6PLAYER(player);
    return player;
}

void DummyPlayer_FixLinks__FP4Moby(Moby *self)
{
    DummyPlayerParams *params = self->params;
    DummyPlayerState *state = self->state;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->link, 0);
    state->player = Construct(state->playerData);
    PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(state->player, (const struct PLR_VTABLE *)D_L04_00289540,
                                               params->link.moby != 0 ? params->link.moby : self);
}
