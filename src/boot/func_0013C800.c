/* func_0013C800 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013C800; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and reads its float at 0x54 through
 * func_0013DD40. Returns the error code of the lookup when it is not zero,
 * else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013DD40(void *group, float *value);

int func_0013C800(void *handle, float *value)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013DD40(group, value);
}
