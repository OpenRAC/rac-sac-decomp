/* func_0013CF00 -- 92 bytes.
 *
 * A function of the boot executable at 0x0013CF00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and passes it with the other three
 * arguments to func_0013E6B8, which uses none of them and returns the constant
 * 50. Returns the error code of the lookup when it is not zero, else the
 * result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013E6B8(void *group, int arg1, int arg2, int arg3);

int func_0013CF00(void *handle, int arg1, int arg2, int arg3)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013E6B8(group, arg1, arg2, arg3);
}
