/* func_0013A250 -- 108 bytes.
 *
 * A function of the boot executable at 0x0013A250; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_0015C030. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015C030(void *object, float *a, float *b, float *c, float *total);

int func_0013A250(void *handle, float *a, float *b, float *c, float *total)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015C030(object, a, b, c, total);
}
