/* func_0013CC10 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013CC10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and adds the other group to it through
 * func_0013D568. Returns the error code of the lookup when it is not zero,
 * else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013D568(void *group, void *child);

int func_0013CC10(void *handle, void *child)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013D568(group, child);
}
