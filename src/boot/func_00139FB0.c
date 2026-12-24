/* func_00139FB0 -- 108 bytes.
 *
 * A function of the boot executable at 0x00139FB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the arguments on
 * to func_0015A0F0. Returns the error code when the handle is not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015A0F0(void *object, int a1, float x, float y, int a2);

int func_00139FB0(void *handle, int a1, int a2, float x, float y)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_0015A0F0(object, a1, x, y, a2);
}
