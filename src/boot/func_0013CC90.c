/* func_0013CC90 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013CC90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and reads the subgroup with the given
 * index through func_0013E508. Returns the error code of the lookup when it is
 * not zero, else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013E508(void *group, int index, void **out);

int func_0013CC90(void *handle, int index, void **out)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013E508(group, index, out);
}
