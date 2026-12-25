/* QwarkPlayerMoby_Init__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the Qwark player inside the state of his moby the first time, then ties the two
 * together. The result of tying them is not used.
 */

typedef struct QWARK { int unk_00; } QWARK;

typedef struct QwarkPlayerState {
    QWARK *player;                          /* 0x00 */
    QWARK storage;                          /* 0x04 */
} QwarkPlayerState;

typedef struct Moby {
    char pad_00[0x58];
    QwarkPlayerState *state;                /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;

extern QWARK *__5QWARK(QWARK *self);
extern int QWARK_SetMoby__FP5QWARKP4Moby(QWARK *player, Moby *moby);

static __inline__ QWARK *Construct(QWARK *mem)
{
    if (mem != 0) {
        __5QWARK(mem);
    }
    return mem;
}

void QwarkPlayerMoby_Init__FP4Moby(Moby *moby)
{
    QwarkPlayerState *state = moby->state;

    if (g_moby_firstInit) {
        Construct(&state->storage);
    }
    state->player = &state->storage;
    QWARK_SetMoby__FP5QWARKP4Moby(state->player, moby);
}
