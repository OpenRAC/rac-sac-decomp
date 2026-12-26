/* func_0013B350 -- 72 bytes.
 *
 * A function of the boot executable at 0x0013B350; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Same shape as func_0013B240: when the call to func_00143A10 returns an error
 * code, the caller's second argument is cleared if non-null and the code is
 * returned; otherwise func_00144188 is called with the local value and that
 * argument, and its result is returned.
 */

extern int func_00143A10(unsigned int packed, int *out);
extern int func_00144188(int value, float *out);

int func_0013B350(unsigned int packed, float *a1)
{
    int local;
    int result;

    result = func_00143A10(packed, &local);
    if (result) {
        if (a1)
            *a1 = 0;
        return result;
    }
    return func_00144188(local, a1);
}
