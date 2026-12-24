/* func_00139CD0 -- 44 bytes.
 *
 * A function of the boot executable at 0x00139CD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it to
 * func_0015BD50. Returns the error code when the handle is not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BD50(void *object);

int func_00139CD0(void *handle)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015BD50(object);
}
