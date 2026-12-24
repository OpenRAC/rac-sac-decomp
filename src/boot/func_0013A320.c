/* func_0013A320 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013A320; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * argument to func_0015C140. Returns the error code when the handle is not
 * valid.
 * func_0015C140 takes no notice of what it is given and returns the
 * constant 79; the retail code passes the arguments all the same.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C140(void *object, int a1);

int func_0013A320(void *handle, int a1)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015C140(object, a1);
}
