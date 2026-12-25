/* Arena_QuitIsAllowed__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player may leave the challenge: at least two challenges of
 * the level are unlocked.
 */

extern int G_levelId;
extern unsigned int Arena_GetChallengesUnlockedCount__FUi(unsigned int level);

int Arena_QuitIsAllowed__Fv(void)
{
    return Arena_GetChallengesUnlockedCount__FUi(G_levelId) >= 2;
}
