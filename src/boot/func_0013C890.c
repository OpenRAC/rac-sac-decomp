/* func_0013C890 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013C890; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and reads its floats at 0x44 and 0x48
 * through func_0013DE08. Returns the error code of the lookup when it is not
 * zero, else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013DE08(void *group, float *first, float *second);

int func_0013C890(void *handle, float *first, float *second)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013DE08(group, first, second);
}
