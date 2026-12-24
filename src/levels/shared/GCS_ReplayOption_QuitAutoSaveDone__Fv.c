/* GCS_ReplayOption_QuitAutoSaveDone__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves for level 1 once the automatic save is done, without asking for another save on the
 * way.
 */

extern unsigned char UPDATE_G_RequestAutoSaveNextLevelChange;
extern int UPDATE_ChangeToLevel__Fib(int level, int flag);

void GCS_ReplayOption_QuitAutoSaveDone__Fv(void)
{
    UPDATE_G_RequestAutoSaveNextLevelChange = 0;
    UPDATE_ChangeToLevel__Fib(1, 1);
}
