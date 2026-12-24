/* func_00148F68 -- 60 bytes.
 *
 * A function of the boot executable at 0x00148F68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the object with func_00149098 and passes on its error, otherwise
 * returns the result of func_00149120 with the same arguments.
 */

extern int func_00149098(void *self, void **out);
extern int func_00149120(void *self, int *value);

int func_00148F68(void *self, int *value)
{
    void *object;
    int result = func_00149098(self, &object);
    if (result) return result;
    return func_00149120(object, value);
}
