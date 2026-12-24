/* Lvl03DanceController_SnapClankToRoot__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches Clank's object to the dance controller's root effect.
 */

struct EffectCallback {
    char pad_00[0x4];
};

typedef struct Moby {
    char pad_00[0x58];
    struct DanceState *state;       /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct DanceState {
    char pad_000[0x190];
    struct EffectCallback root;     /* 0x190 */
} DanceState;

extern Moby *D_L07_0025BFC0;
extern PLAYER *g_pActivePlayer;

extern int AttachEffect__14EffectCallbackP4Moby(struct EffectCallback *self, Moby *moby);

void Lvl03DanceController_SnapClankToRoot__Fv(void)
{
    DanceState *state = D_L07_0025BFC0->state;

    AttachEffect__14EffectCallbackP4Moby(&state->root, g_pActivePlayer->moby);
}
