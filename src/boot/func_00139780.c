/* func_00139780 -- 108 bytes.
 *
 * A function of the boot executable at 0x00139780; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the other
 * arguments on to func_0015BB68. Returns the error code when the handle is
 * not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BB68(void *object, int a, int b, int c, int d);

int func_00139780(void *handle, int a, int b, int c, int d)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_0015BB68(object, a, b, c, d);
}
