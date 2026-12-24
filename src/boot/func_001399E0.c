/* func_001399E0 -- 60 bytes.
 *
 * A function of the boot executable at 0x001399E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * argument to func_00158F98. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_00158F98(void *object, void *argument);

int func_001399E0(void *handle, void *argument)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_00158F98(object, argument);
}
