/* GU_FadeToDeath__FP6PLAYER -- 80 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the fade overlay going towards opaque black; once the overlay has
 * reached its final alpha, the player is declared dead and a level restart is
 * requested.
 */

typedef struct PLAYER PLAYER;

extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char up, unsigned char down,
                                            unsigned char mode, int flag);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(PLAYER *player);

void GU_FadeToDeath__FP6PLAYER(PLAYER *player)
{
    FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
    if (FADEOVERLAY_IsAtFinalUpAlpha__Fv())
        PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(player);
}
