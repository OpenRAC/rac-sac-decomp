/* func_0013A0E0 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013A0E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_0015C7C8. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015C7C8(void *object, int *a, int *b);

int func_0013A0E0(void *handle, int *a, int *b)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015C7C8(object, a, b);
}
