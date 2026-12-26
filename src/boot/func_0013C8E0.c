/* func_0013C8E0 -- 64 bytes.
 *
 * A function of the boot executable at 0x0013C8E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013DB70(self, &local) and returns its result if it is non-zero.
 * Otherwise returns the result of func_0013DE30(local, flag, 1). The frame uses
 * 16-byte slots.
 */

extern int func_0013DB70(void *self, int *out);
extern int func_0013DE30(int value, int flag, int store);

int func_0013C8E0(void *self, int flag)
{
    int local;
    int result = func_0013DB70(self, &local);

    if (result != 0) {
        return result;
    }
    return func_0013DE30(local, flag, 1);
}
