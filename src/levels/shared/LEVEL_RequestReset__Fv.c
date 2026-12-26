/* Apply this operation with its measured field and call bindings. */

extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, void *arg);

void LEVEL_RequestReset__Fv(void)
{
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(9, (void *)0);
}
