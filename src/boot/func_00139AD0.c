/* func_00139AD0 -- 124 bytes.
 *
 * A function of the boot executable at 0x00139AD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_00158D40. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_00158D40(void *object, unsigned int entryHandle, int *kind, char *name,
                         int nameSize, int *value);

int func_00139AD0(void *handle, unsigned int entryHandle, int *kind, char *name, int nameSize, int *value)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_00158D40(object, entryHandle, kind, name, nameSize, value);
}
