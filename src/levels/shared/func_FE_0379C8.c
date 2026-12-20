/* func_FE_0379C8 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the three pause-mode update steps unless the pause-mode data is
 * idle; clears a flag byte in the pause-mode data when its counters are zero.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0BC530.c.
 */

extern char g_PauseModeData[];
extern void func_FE_037A20(void);
extern void func_FE_037968(void);
extern void func_FE_037A28(void);

void func_FE_0379C8(void)
{
    char *p = g_PauseModeData;

    if (*(int *)(p + 0x28) == 0) {
        if (*(int *)(p + 0x60) == 0) {
            p[0x24] = 0;
        }
        if (*(int *)(p + 0x10) == 0) {
            return;
        }
    }
    func_FE_037A20();
    func_FE_037968();
    func_FE_037A28();
}
