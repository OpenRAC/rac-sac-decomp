/* func_00139258 -- 108 bytes.
 *
 * A function of the boot executable at 0x00139258; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the other
 * arguments on to func_00158088. Returns the error code when the handle is
 * not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_00158088(void *object, int index, char *buffer, int size, void *info);

int func_00139258(void *handle, int index, char *buffer, int size, void *info)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_00158088(object, index, buffer, size, info);
}
