/* func_00139980 -- 92 bytes.
 *
 * A function of the boot executable at 0x00139980; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_0015BCA0. Returns the error code when the handle is not
 * valid.
 * func_0015BCA0 uses none of its arguments.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BCA0(void *object, int argument_2, int argument_3, int argument_4);

int func_00139980(void *handle, int argument_2, int argument_3, int argument_4)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015BCA0(object, argument_2, argument_3, argument_4);
}
