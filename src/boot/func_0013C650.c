/* func_0013C650 -- 128 bytes.
 *
 * A function of the boot executable at 0x0013C650; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the channel behind a handle and passes it with the other four
 * arguments to func_001453F0. When the lookup fails, the words the last two
 * arguments point to are set to zero, where they are given, and the error code
 * of the lookup is returned.
 */

extern int func_00143A10(unsigned int handle, void **channel);
extern int func_001453F0(void *channel, int arg1, int arg2, int *arg3, int *arg4);

int func_0013C650(unsigned int handle, int arg1, int arg2, int *arg3, int *arg4)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result != 0) {
        if (arg3) *arg3 = 0;
        if (arg4) *arg4 = 0;
        return result;
    }
    return func_001453F0(channel, arg1, arg2, arg3, arg4);
}
