/* func_00139D00 -- 44 bytes.
 *
 * A function of the boot executable at 0x00139D00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it to
 * func_00159B08. Returns the error code when the handle is not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_00159B08(void *object);

int func_00139D00(void *handle)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_00159B08(object);
}
