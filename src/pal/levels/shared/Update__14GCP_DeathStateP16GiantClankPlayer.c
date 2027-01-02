/* Update__14GCP_DeathStateP16GiantClankPlayer -- 128 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Once the moby's animation time has passed the threshold, starts the fade
 * overlay; when the fade has reached its final alpha, counts the player's
 * death and requests the level restart. Always reports -1.
 */
struct GiantClankPlayer {
    char pad_00[0x260];
    void *moby_260;
};

extern float MOBY_GetMobyAnimTime__FPC4Moby(const void *m);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, int w, int h, int mode, int flag);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void GLOBALVARS_CountPlayerDeath__Fv(void);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(void *p);

int Update__14GCP_DeathStateP16GiantClankPlayer(void *self, struct GiantClankPlayer *o)
{
    if (MOBY_GetMobyAnimTime__FPC4Moby(o->moby_260) >= 2.6666667f) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000u, 32, 32, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv() != 0) {
            GLOBALVARS_CountPlayerDeath__Fv();
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(o);
        }
    }
    return -1;
}
