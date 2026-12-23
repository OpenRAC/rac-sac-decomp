/* func_L01_0A70B0 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fades the screen in and moves on to state 4 once it is fully visible.
 */

extern float D_L01_00265E64;
extern int D_L01_00265E48;

void func_L01_0A70B0(void)
{
    D_L01_00265E64 += 0.6f;
    if (D_L01_00265E64 > 1.0f) {
        D_L01_00265E64 = 1.0f;
    }
    if (D_L01_00265E64 == 1.0f) {
        D_L01_00265E48 = 4;
    }
}
