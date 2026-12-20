/* func_L01_12D168 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a local record, sets a flag bit in it, registers it and forwards
 * the result to another helper unless the result is -1.
 * Adapted from Size Matters src/levels/06_challax/LEVEL_06_183258.c.
 */

extern void func_L01_12D000(void *record);
extern int PAR_HackRegisterSystemPostInit__FPC10PAR_System(void *record);
extern void func_L01_12D0A0(int result, void *obj, int arg);

void func_L01_12D168(void *obj, int arg)
{
    unsigned char local[0x20];
    int r;

    func_L01_12D000(local);
    local[10] |= 1;
    r = PAR_HackRegisterSystemPostInit__FPC10PAR_System(local);
    if (r != -1) {
        func_L01_12D0A0(r, obj, arg);
    }
}
