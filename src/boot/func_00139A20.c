/* func_00139A20 -- 76 bytes.
 *
 * A function of the boot executable at 0x00139A20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_00158BB0. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_00158BB0(void *object, int kind, int *count);

int func_00139A20(void *handle, int kind, int *count)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_00158BB0(object, kind, count);
}
