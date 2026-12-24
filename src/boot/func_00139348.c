/* func_00139348 -- 60 bytes.
 *
 * A function of the boot executable at 0x00139348; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the other
 * argument on to func_0015B7A8. Returns the error code when the handle is
 * not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015B7A8(void *object, int a1);

int func_00139348(void *handle, int a1)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_0015B7A8(object, a1);
}
