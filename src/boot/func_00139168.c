/* func_00139168 -- 44 bytes.
 *
 * A function of the boot executable at 0x00139168; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and calls func_0015B5D0
 * with it. Returns the error code when the handle is not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015B5D0(void *object);

int func_00139168(void *handle)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_0015B5D0(object);
}
