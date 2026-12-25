/* PAUSEMODE_GoIntoRoutedPauseMode__Fb -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters pause mode on the entry screen that was routed beforehand, passing
 * the caller's flag on.
 */

typedef struct {
    unsigned int entryScreen;   /* 0x00 */
} PauseModeData;

extern PauseModeData g_PauseModeData;

extern int PAUSEMODE_SetPauseMode__FUibT1(unsigned int mode, int flagA, int flagB);

int PAUSEMODE_GoIntoRoutedPauseMode__Fb(int flag)
{
    return PAUSEMODE_SetPauseMode__FUibT1(g_PauseModeData.entryScreen, flag, 0);
}
