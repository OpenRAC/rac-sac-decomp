/* func_00148E68 -- 92 bytes.
 *
 * A function of the boot executable at 0x00148E68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the object with func_00149098 and passes on its error, otherwise
 * returns the result of func_00149100 with the same arguments.
 */

extern int func_00149098(void *self, void **out);
extern int func_00149100(void *self, int arg1, int arg2, int arg3);

int func_00148E68(void *self, int arg1, int arg2, int arg3)
{
    void *object;
    int result = func_00149098(self, &object);
    if (result) return result;
    return func_00149100(object, arg1, arg2, arg3);
}
