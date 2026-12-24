/* func_00148F28 -- 60 bytes.
 *
 * A function of the boot executable at 0x00148F28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the object with func_00149098 and passes on its error, otherwise
 * returns the result of func_00149110 with the same arguments.
 */

extern int func_00149098(void *self, void **out);
extern int func_00149110(void *self, int arg1);

int func_00148F28(void *self, int arg1)
{
    void *object;
    int result = func_00149098(self, &object);
    if (result) return result;
    return func_00149110(object, arg1);
}
