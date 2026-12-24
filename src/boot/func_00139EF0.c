/* func_00139EF0 -- 124 bytes.
 *
 * A function of the boot executable at 0x00139EF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_0015BE78. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BE78(void *object, unsigned int index, void *first, void *second, void *third,
                         void *fourth);

int func_00139EF0(void *handle, unsigned int index, void *first, void *second, void *third, void *fourth)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015BE78(object, index, first, second, third, fourth);
}
