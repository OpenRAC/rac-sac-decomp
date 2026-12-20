/* EndMemCardGameMode__14MemCardManager -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the memory card game mode when it is active: closes the HUD
 * diagnostics if they are showing, restores the saved controller context and
 * switches back to the saved game mode.
 */

typedef struct MemCardManager {
    unsigned char pad_00[0x718]; /* 0x00 */
    int savedMode;               /* 0x718 */
    int savedParam;              /* 0x71C */
    int savedContext;            /* 0x720 */
} MemCardManager;

extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern int HUDDIAG_IsShowing__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int param);

void EndMemCardGameMode__14MemCardManager(MemCardManager *self)
{
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(15) == 0) {
        return;
    }
    if (HUDDIAG_IsShowing__Fv()) {
        HUDDIAG_Terminate__Fb(0);
    }
    CONTROLLER_SetActiveContext__FUi(self->savedContext);
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(self->savedMode, self->savedParam);
}
