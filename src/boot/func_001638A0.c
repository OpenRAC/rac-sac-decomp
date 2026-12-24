/* func_001638A0 -- 36 bytes.
 *
 * A function of the boot executable at 0x001638A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_001682C0 with its own four arguments and a third argument of 1
 * put between them, and returns the result.
 */

extern int func_001682C0(void *handle, void *buffer, unsigned int size, unsigned int count, unsigned int *read);

int func_001638A0(void *handle, void *buffer, unsigned int count, unsigned int *read)
{
    return func_001682C0(handle, buffer, 1, count, read);
}
