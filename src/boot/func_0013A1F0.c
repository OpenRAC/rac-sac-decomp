/* func_0013A1F0 -- 92 bytes.
 *
 * A function of the boot executable at 0x0013A1F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_0015B920. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015B920(void *object, int *first, int *second, int *total);

int func_0013A1F0(void *handle, int *first, int *second, int *total)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015B920(object, first, second, total);
}
