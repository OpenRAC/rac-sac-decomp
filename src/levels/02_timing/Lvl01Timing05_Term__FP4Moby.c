/* Lvl01Timing05_Term__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the player's moby back the callback it had before the section, destroys the
 * section's prop and activates the second controller context.
 */

typedef struct MobyAnim {
    char pad_00[0xB0];
    void *postAnimCallback;     /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[0xC];
    struct Timing05State *state; /* 0x58 */
} Moby;

typedef struct Timing05State {
    Moby *prop;                 /* 0x00 */
    void *previousCallback;     /* 0x04 */
} Timing05State;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

void Lvl01Timing05_Term__FP4Moby(Moby *self)
{
    Timing05State *state = self->state;

    g_pActivePlayer->moby->anim->postAnimCallback = state->previousCallback;
    MOBY_DestroyMoby__FP4MobybN21(state->prop, 1, 1, 1);
    CONTROLLER_SetActiveContext__FUi(2);
}
