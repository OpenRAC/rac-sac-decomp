/* func_00148E28 -- 60 bytes.
 *
 * A function of the boot executable at 0x00148E28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * If func_00149098(self, &local) fails (returns non-zero), returns its result.
 * Otherwise returns the result of func_001490F8(local, arg2).
 */

extern int func_00149098(int a, int *out);
extern int func_001490F8(int a, void *b);

int func_00148E28(int a, void *b)
{
    int local;
    int result = func_00149098(a, &local);

    if (result) return result;
    return func_001490F8(local, b);
}
