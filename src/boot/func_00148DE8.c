/* func_00148DE8 -- 60 bytes.
 *
 * A function of the boot executable at 0x00148DE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Same shape as func_00148D68, but the second call takes a float argument,
 * which is kept in a callee-saved register across the first call.
 */

extern int func_149098(int a, int *out);
extern int func_1490F0(int a, float b);

int func_00148DE8(int a, float b)
{
    int local;
    int result = func_149098(a, &local);

    if (result) return result;
    return func_1490F0(local, b);
}
