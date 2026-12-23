/* PLAYER_SetFlags__FG9PLR_FLAGS -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes a flag block on to the active player.
 */

typedef struct PLAYER PLAYER;

typedef struct PLR_FLAGS {
    unsigned char bits[16];
} PLR_FLAGS;

extern PLAYER *g_pActivePlayer;
extern void PLAYER_SetFlags__FP6PLAYERG9PLR_FLAGS(PLAYER *player, PLR_FLAGS flags);

void PLAYER_SetFlags__FG9PLR_FLAGS(PLR_FLAGS flags)
{
    PLAYER_SetFlags__FP6PLAYERG9PLR_FLAGS(g_pActivePlayer, flags);
}
