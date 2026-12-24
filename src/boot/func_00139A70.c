/* func_00139A70 -- 92 bytes.
 *
 * A function of the boot executable at 0x00139A70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_0015BCA8. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BCA8(void *object, int kind, int a, int b);

int func_00139A70(void *handle, int kind, int a, int b)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015BCA8(object, kind, a, b);
}
