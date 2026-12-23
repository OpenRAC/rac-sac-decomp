/* func_L04_0FC408 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes a moby on when it is the one the active player holds and the player's flag for it is
 * set.
 */

typedef struct PLAYER {
    char pad_000[0x22C];
    void *moby_22C;                 /* 0x22C */
    char pad_230[0x34];
    int flags_264;                  /* 0x264 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void func_L04_0FC448(void *moby, PLAYER *player);

void func_L04_0FC408(void *moby)
{
    if (g_pActivePlayer->moby_22C == moby && (g_pActivePlayer->flags_264 & 2)) {
        func_L04_0FC448(moby, g_pActivePlayer);
    }
}
