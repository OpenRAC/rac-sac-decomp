/* func_0013CD60 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013CD60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and passes it with the other two
 * arguments to func_0013D850. Returns the error code of the lookup when it is
 * not zero, else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013D850(void *group, void *value, void **out);

int func_0013CD60(void *handle, void *value, void **out)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013D850(group, value, out);
}
