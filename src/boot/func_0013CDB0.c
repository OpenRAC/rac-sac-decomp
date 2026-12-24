/* func_0013CDB0 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013CDB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and copies its name into the buffer
 * through func_0013E5D8. Returns the error code of the lookup when it is not
 * zero, else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013E5D8(void *group, char *name, int length);

int func_0013CDB0(void *handle, char *name, int length)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013E5D8(group, name, length);
}
