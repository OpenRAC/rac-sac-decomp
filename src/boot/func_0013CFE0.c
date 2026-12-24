/* func_0013CFE0 -- 108 bytes.
 *
 * A function of the boot executable at 0x0013CFE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and passes it with the other four
 * arguments to func_0013E6F0. Returns the error code of the lookup when it is
 * not zero, else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013E6F0(void *group, int arg1, int arg2, int *arg3, void *arg4);

int func_0013CFE0(void *handle, int arg1, int arg2, int *arg3, void *arg4)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013E6F0(group, arg1, arg2, arg3, arg4);
}
