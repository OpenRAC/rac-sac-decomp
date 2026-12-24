/* func_00139D90 -- 92 bytes.
 *
 * A function of the boot executable at 0x00139D90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_0015BF38. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BF38(void *object, float *a, float *b, float *c);

int func_00139D90(void *handle, float *a, float *b, float *c)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015BF38(object, a, b, c);
}
