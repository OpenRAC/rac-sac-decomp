/* func_001393C8 -- 108 bytes.
 *
 * A function of the boot executable at 0x001393C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the other
 * arguments on to func_0015B8D0. Returns the error code when the handle is
 * not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015B8D0(void *object, int a1, int a2, int a3, int a4);

int func_001393C8(void *handle, int a1, int a2, int a3, int a4)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_0015B8D0(object, a1, a2, a3, a4);
}
