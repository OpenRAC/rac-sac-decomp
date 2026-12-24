/* func_0013C6D0 -- 44 bytes.
 *
 * A function of the boot executable at 0x0013C6D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and releases it through func_0013DB98.
 * Returns the error code of the lookup when it is not zero, else the result of
 * the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013DB98(void *group);

int func_0013C6D0(void *handle)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013DB98(group);
}
