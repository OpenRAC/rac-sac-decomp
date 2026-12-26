/* LEVELSTARTUP_SetState_SetSaveGamePSPContentData__Fv -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern int g_UpdateLoopState;

void LEVELSTARTUP_SetState_SetSaveGamePSPContentData__Fv(void)
{
    g_UpdateLoopState = 0x32;
}
