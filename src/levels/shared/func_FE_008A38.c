/* func_FE_008A38 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the controller for development shortcuts: one button switches
 * between the game modes 4 and 14, and the keys 0x41 to 0x44 start a level.
 */

extern void CONTROLLER_Update__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern int UPDATE_ChangeToLevel__Fib(int level, int record);
extern int TestKey__11ApeInputMgri(int key);

void func_FE_008A38(void)
{
    int level = -1;

    CONTROLLER_Update__Fv();
    if (CONTROLLER_GetButtonsPressed__FUi(1) & 0x400) {
        if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(4)) {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(14, 0);
        } else if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(14)) {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        }
    }
    if (TestKey__11ApeInputMgri(0x41) == 2) {
        level = 1;
    }
    if (TestKey__11ApeInputMgri(0x42) == 2) {
        level = 1;
    }
    if (TestKey__11ApeInputMgri(0x43) == 2) {
        level = 3;
    }
    if (TestKey__11ApeInputMgri(0x44) == 2) {
        level = 2;
    }
    if (level != -1) {
        UPDATE_ChangeToLevel__Fib(level, 1);
    }
}
