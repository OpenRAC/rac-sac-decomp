/* func_0013CB60 -- 172 bytes.
 *
 * A function of the boot executable at 0x0013CB60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and passes it with the eight floats to
 * func_0013E390. Returns the error code of the lookup when it is not zero,
 * else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013E390(void *group, float value1, float value2, float value3,
        float value4, float value5, float value6, float value7, float value8);

int func_0013CB60(void *handle, float value1, float value2, float value3,
        float value4, float value5, float value6, float value7, float value8)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013E390(group, value1, value2, value3, value4, value5, value6, value7, value8);
}
