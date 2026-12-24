/* func_0013C608 -- 72 bytes.
 *
 * A function of the boot executable at 0x0013C608; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the channel behind a handle and reads one of its fields through
 * func_001453D0. When the lookup fails, the output is set to zero, if there
 * is one, and the error code of the lookup is returned.
 */

extern int func_00143A10(unsigned int handle, void **channel);
extern int func_001453D0(void *channel, int *value);

int func_0013C608(unsigned int handle, int *value)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result != 0) {
        if (value) *value = 0;
        return result;
    }
    return func_001453D0(channel, value);
}
