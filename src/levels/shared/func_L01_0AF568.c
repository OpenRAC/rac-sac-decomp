/* func_L01_0AF568 -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a number for the current level; the second function moves the game to the
 * highest level that can be reached.
 */

extern unsigned int G_levelId;
extern int GLOBALVARS_GetHighestLevelCanGoTo__Fv(void);
extern int UPDATE_ChangeToLevel__Fib(int level, int now);

int func_L01_0AF568(void)
{
    switch (G_levelId) {
    case 8:
        return 15;
    case 0x11:
        return 3;
    case 0x1A:
        return 2;
    }
    return 15;
}

void func_L01_0AF5C0(void)
{
    int level = GLOBALVARS_GetHighestLevelCanGoTo__Fv();
    UPDATE_ChangeToLevel__Fib(level, 1);
}
