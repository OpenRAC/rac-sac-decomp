/* func_00139870 -- 60 bytes.
 *
 * A function of the boot executable at 0x00139870; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the other
 * argument on to func_00158800. Returns the error code when the handle is
 * not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_00158800(void *object, int mode);

int func_00139870(void *handle, int mode)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_00158800(object, mode);
}
