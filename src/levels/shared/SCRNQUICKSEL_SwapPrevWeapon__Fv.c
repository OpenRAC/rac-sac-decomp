/* SCRNQUICKSEL_SwapPrevWeapon__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swaps the player's weapon with the previous one, unless quick select is
 * blocked. Returns whether it swapped.
 */

typedef struct PLAYER PLAYER;

extern int D_L01_003A9258;
extern PLAYER *g_pActivePlayer;

extern void WEAPON_SwapWithPrevWeapon__FP6PLAYER(PLAYER *player);

int SCRNQUICKSEL_SwapPrevWeapon__Fv(void)
{
    if (D_L01_003A9258 != 0) {
        return 0;
    }
    WEAPON_SwapWithPrevWeapon__FP6PLAYER(g_pActivePlayer);
    return 1;
}
