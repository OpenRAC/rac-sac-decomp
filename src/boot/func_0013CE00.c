/* func_0013CE00 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013CE00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and reads its field at 0x34 through
 * func_0013E638. Returns the error code of the lookup when it is not zero,
 * else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013E638(void *group, int *value);

int func_0013CE00(void *handle, int *value)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013E638(group, value);
}
