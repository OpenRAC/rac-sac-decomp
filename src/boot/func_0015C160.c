/* func_0015C160 -- 28 bytes.
 *
 * A function of the boot executable at 0x0015C160; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0015A258 with the same arguments and the bit 0x80 added to the
 * mode, and returns the result.
 */

extern int func_0015A258(void *self, const char *name, unsigned int mode, void *info, void **result);

int func_0015C160(void *self, const char *name, unsigned int mode, void *info, void **result)
{
    return func_0015A258(self, name, mode | 0x80, info, result);
}
