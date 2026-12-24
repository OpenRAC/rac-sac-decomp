/* func_00139E70 -- 124 bytes.
 *
 * A function of the boot executable at 0x00139E70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_00159D80. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_00159D80(void *object, unsigned int index, const void *position,
                         const void *velocity, const void *forward, const void *up);

int func_00139E70(void *handle, unsigned int index, const void *position, const void *velocity,
                  const void *forward, const void *up)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_00159D80(object, index, position, velocity, forward, up);
}
