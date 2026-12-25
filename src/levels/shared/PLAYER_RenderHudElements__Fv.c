/* PLAYER_RenderHudElements__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the reticle while the active player looks in first person, otherwise runs the
 * HUD handler of the player if it has one.
 */

typedef struct PLAYER PLAYER;

typedef struct {
    char pad_00[0x14];
    void (*renderHud)(PLAYER *player); /* 0x14 */
} PLR_VTABLE;

struct PLAYER {
    char pad_000[0x574];
    const PLR_VTABLE *vtable; /* 0x574 */
};

extern PLAYER *g_pActivePlayer;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_RenderReticle__FP6PLAYER(PLAYER *player);

void PLAYER_RenderHudElements__Fv(void)
{
    if (FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer)) {
        FIRSTPERSON_RenderReticle__FP6PLAYER(g_pActivePlayer);
    } else if (g_pActivePlayer->vtable != 0 && g_pActivePlayer->vtable->renderHud != 0) {
        g_pActivePlayer->vtable->renderHud(g_pActivePlayer);
    }
}
