/* HoloDisguise_GetClankDisguiseInfo__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the disguise information of the active player's holo disguise, or null
 * when there is none.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_0000[0x11E0];
    Moby *holoDisguise;            /* 0x11E0 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void *HoloDisguise_GetClankDisguiseInfo__FP4Moby(Moby *moby);

void *HoloDisguise_GetClankDisguiseInfo__Fv(void)
{
    Moby *disguise = g_pActivePlayer->holoDisguise;

    if (disguise == 0) {
        return 0;
    }
    return HoloDisguise_GetClankDisguiseInfo__FP4Moby(disguise);
}
