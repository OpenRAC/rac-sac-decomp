/* Arena_StartChallenge__FUii -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an arena challenge. In the arena's own level it clears the counters,
 * announces a revisit and restores the wrench power; from another level it
 * records the challenge and changes level. A small function that raises a flag
 * follows it.
 */

extern int G_levelId;
extern int g_NextLevel;
extern int D_L01_0031C584;
extern int D_L01_0031C580;
extern unsigned int D_L01_002541E0;
extern unsigned char D_L01_00254B29;

extern unsigned int Arena_GetWinCount__FUiUi(unsigned int level, unsigned int challenge);
extern void RENDEREFFECT_ActivateRevisitText__Fv(void);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void Wrench_SetWrenchPower__F12WRENCHPOWERS(int power);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern void SetNextLevel__Fi(int level);
extern int UPDATE_ChangeToLevel__Fib(int level, int flag);

void Arena_StartChallenge__FUii(unsigned int challenge, int level)
{
    if (G_levelId == level) {
        D_L01_002541E0 = challenge;
        D_L01_0031C580 = 0;
        D_L01_0031C584 = 0;
        if (Arena_GetWinCount__FUiUi(level, challenge) != 0) {
            RENDEREFFECT_ActivateRevisitText__Fv();
        }
        Wrench_SetWrenchPower__F12WRENCHPOWERS(GLOBAL_GetFlag__FUiUc(0xCC, 0xFF));
    } else {
        GLOBAL_SetFlag__FUiUcUc(0xAC, challenge + 1, 0xFF);
        SetNextLevel__Fi(level);
        UPDATE_ChangeToLevel__Fib(g_NextLevel, 1);
    }
}

void func_L01_03F628(void)
{
    D_L01_00254B29 = 1;
}
