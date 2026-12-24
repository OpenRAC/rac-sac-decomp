/* func_0013CE40 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013CE40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the group behind a handle and reads the value at 0x74 of its
 * channel with the given index through func_0013E658. Returns the error code
 * of the lookup when it is not zero, else the result of the call.
 */

extern int func_0013DB70(void *handle, void **group);
extern int func_0013E658(void *group, int index, void **value);

int func_0013CE40(void *handle, int index, void **value)
{
    void *group;
    int result = func_0013DB70(handle, &group);
    if (result != 0) return result;
    return func_0013E658(group, index, value);
}
