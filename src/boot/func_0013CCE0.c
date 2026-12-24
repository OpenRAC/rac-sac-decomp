/* func_0013CCE0 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013CCE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and reads its field at 0x20, the parent
 * group, through func_0013E588. Returns the error code of the lookup when it
 * is not zero, else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013E588(void *group, void **out);

int func_0013CCE0(void *handle, void **out)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013E588(group, out);
}
