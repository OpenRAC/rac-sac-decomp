/* func_0013B800 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013B800; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00143A10; if it returns a non-zero error code the function returns
 * that code, otherwise it calls func_00144468 with the local value and the
 * second argument, and returns the result of that call.
 */

extern int func_00143A10(unsigned int packed, int *out);
extern int func_00144468(int object, unsigned int value);

int func_0013B800(unsigned int packed, unsigned int value)
{
    int local;
    int result;

    result = func_00143A10(packed, &local);
    if (result)
        return result;
    return func_00144468(local, value);
}
