/* func_0013CB10 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013CB10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and passes it with the two pointers to
 * func_0013E2E8. Returns the error code of the lookup when it is not zero,
 * else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013E2E8(void *group, void *first, void *second);

int func_0013CB10(void *handle, void *first, void *second)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013E2E8(group, first, second);
}
