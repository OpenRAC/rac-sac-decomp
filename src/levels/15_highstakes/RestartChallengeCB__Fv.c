/* RestartChallengeCB__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the arena skip requests of the high stakes level and restarts it.
 */

extern unsigned char G_highStakes_SkipFowardToArena1;
extern unsigned char G_highStakes_SkipFowardToArena2;
extern unsigned char G_highStakes_SkipCurrentArenaChallenge;

extern void LEVEL_RequestRestart__Fv(void);

void RestartChallengeCB__Fv(void)
{
    G_highStakes_SkipFowardToArena1 = 0;
    G_highStakes_SkipFowardToArena2 = 0;
    G_highStakes_SkipCurrentArenaChallenge = 0;
    LEVEL_RequestRestart__Fv();
}
