/* func_0013B778 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013B778; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00143A10; if it returns a non-zero error code the function returns
 * that code, otherwise it calls func_00141B40 with the local value and the
 * second argument, and returns the result of that call.
 */

extern int func_00143A10(unsigned int packed, int *out);
extern int func_00141B40(int object, int flag);

int func_0013B778(unsigned int packed, int flag)
{
    int local;
    int result;

    result = func_00143A10(packed, &local);
    if (result)
        return result;
    return func_00141B40(local, flag);
}
