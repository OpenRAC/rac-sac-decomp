/* func_001392C8 -- 124 bytes.
 *
 * A function of the boot executable at 0x001392C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the other
 * arguments on to func_00158218. Returns the error code when the handle is
 * not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_00158218(void *object, int index, int *out0, int *out1, int *out2, int *out3);

int func_001392C8(void *handle, int index, int *out0, int *out1, int *out2, int *out3)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_00158218(object, index, out0, out1, out2, out3);
}
