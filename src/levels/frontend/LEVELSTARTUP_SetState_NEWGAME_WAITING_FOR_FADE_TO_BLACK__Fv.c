/* LEVELSTARTUP_SetState_NEWGAME_WAITING_FOR_FADE_TO_BLACK__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the update loop to the state that waits for the fade to black of a
 * new game, and asks the memory card client to free its memory.
 */

extern int g_UpdateLoopState;
extern void MEMCARDCLIENT_RequestFreeRam__Fv(void);

void LEVELSTARTUP_SetState_NEWGAME_WAITING_FOR_FADE_TO_BLACK__Fv(void)
{
    g_UpdateLoopState = 30;
    MEMCARDCLIENT_RequestFreeRam__Fv();
}
