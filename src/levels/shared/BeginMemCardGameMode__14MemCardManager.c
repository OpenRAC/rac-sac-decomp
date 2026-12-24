/* BeginMemCardGameMode__14MemCardManager -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the memory card game mode: unless the game is already in that mode,
 * remembers the current mode, its saved parameter and the active controller
 * context in the manager, then switches to the memory card mode.
 */

typedef struct MemCardManager {
    unsigned char pad_00[0x718]; /* 0x00 */
    int savedMode;               /* 0x718 */
    int savedParam;              /* 0x71C */
    int savedContext;            /* 0x720 */
} MemCardManager;

extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void UPDATE_GetGameMode__Fv(int *mode);
extern int UPDATE_GetSavedGameModeParameter__Fv(void);
extern unsigned int CONTROLLER_GetActiveContext__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int param);

void BeginMemCardGameMode__14MemCardManager(MemCardManager *self)
{
    int mode;

    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(15)) {
        return;
    }
    UPDATE_GetGameMode__Fv(&mode);
    self->savedMode = mode;
    self->savedParam = UPDATE_GetSavedGameModeParameter__Fv();
    self->savedContext = CONTROLLER_GetActiveContext__Fv();
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(15, 0);
}
