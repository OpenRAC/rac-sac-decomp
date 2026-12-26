/* GadgetBotController_Reset__FbT0 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restarts the level, first clearing the active continue point and the saved
 * backup when asked to.
 */

extern void LEVEL_ResetBogBackup__Fv(void);
extern void ContinuePoint_ResetActive__Fv(void);
extern void LEVEL_RequestRestart__Fv(void);

void GadgetBotController_Reset__FbT0(int resetContinue, int resetBackup)
{
    if (resetBackup)
        LEVEL_ResetBogBackup__Fv();
    if (resetContinue)
        ContinuePoint_ResetActive__Fv();
    LEVEL_RequestRestart__Fv();
}
