/* func_0013B468 -- 176 bytes.
 *
 * A function of the boot executable at 0x0013B468; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00143A10; if it returns a non-zero error code the function returns
 * that code, otherwise it calls func_001414B0 with the local value, the constant
 * 1 and the eight float parameters, which must survive the first call and are
 * therefore copied into callee-saved float registers, and returns the result
 * of that call.
 */

extern int func_00143A10(unsigned int packed, int *out);
extern int func_001414B0(int value, int flag, float f1, float f2, float f3,
                       float f4, float f5, float f6, float f7, float f8);

int func_0013B468(unsigned int packed, float f1, float f2, float f3, float f4,
                  float f5, float f6, float f7, float f8)
{
    int local;
    int result;

    result = func_00143A10(packed, &local);
    if (result)
        return result;
    return func_001414B0(local, 1, f1, f2, f3, f4, f5, f6, f7, f8);
}
