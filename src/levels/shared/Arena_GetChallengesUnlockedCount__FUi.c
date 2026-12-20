/* Arena_GetChallengesUnlockedCount__FUi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the unlocked challenges among the eight arena slots, skipping
 * slots that have no screenshot id.
 */

extern int Arena_GetScreenshotID__FUi(unsigned int slot);
extern int Arena_IsChallengeUnlocked__FUiUi(unsigned int arg, unsigned int slot);

int Arena_GetChallengesUnlockedCount__FUi(unsigned int arg)
{
    unsigned int i;
    int count = 0;

    for (i = 0; i < 8; i++) {
        if (Arena_GetScreenshotID__FUi(i) != -1) {
            if (Arena_IsChallengeUnlocked__FUiUi(arg, i)) {
                count++;
            }
        }
    }
    return count;
}
