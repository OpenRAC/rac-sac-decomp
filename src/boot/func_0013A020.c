/* func_0013A020 -- 108 bytes.
 *
 * A function of the boot executable at 0x0013A020; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_0015BDF0. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BDF0(void *object, unsigned int index, float *a, float *b, int *c);

int func_0013A020(void *handle, unsigned int index, float *a, float *b, int *c)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015BDF0(object, index, a, b, c);
}
