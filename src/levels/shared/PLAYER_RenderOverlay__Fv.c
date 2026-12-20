/* PLAYER_RenderOverlay__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the first-person damage overlay for the active player when the
 * first-person view is active.
 */

typedef struct PLAYER PLAYER;

extern PLAYER *g_pActivePlayer;
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_RenderDamageOverlay__FP6PLAYER(PLAYER *player);

void PLAYER_RenderOverlay__Fv(void)
{
    if (FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer)) {
        FIRSTPERSON_RenderDamageOverlay__FP6PLAYER(g_pActivePlayer);
    }
}
