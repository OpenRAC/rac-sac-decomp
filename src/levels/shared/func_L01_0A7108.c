/* func_L01_0A7108 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fades the screen out; once it is gone, resets the state, plays a sound and leaves
 * for another game mode.
 */

extern float D_L01_00265E64;
extern int D_L01_00265E48;
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

void func_L01_0A7108(void)
{
    D_L01_00265E64 -= 0.6f;
    if (D_L01_00265E64 < 0.0f) {
        D_L01_00265E64 = 0.0f;
    }
    if (D_L01_00265E64 == 0.0f) {
        D_L01_00265E48 = 0;
        HUDSOUND_Play__F9eHUDSOUND(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    }
}
