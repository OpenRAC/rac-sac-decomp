/* func_00145E58 -- 124 bytes.
 *
 * A function of the boot executable at 0x00145E58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise calls the method at offset 0x94 of the object's method table, on
 * the object moved by the adjustment stored at 0x90, with the remaining
 * arguments, and returns its result. The place of the integer among the
 * floating-point arguments is not known.
 */

typedef struct Object Object;

typedef struct {
    char pad_00[0x90];
    short adjust;       /* 0x90 */
    short unk_92;
    int (*call)(void *self, float, float, float, int); /* 0x94 */
} MethodTable;

struct Object {
    char pad_00[0x18];
    MethodTable *methods; /* 0x18 */
};

extern int func_00148778(Object *handle, Object **out);

int func_00145E58(Object *handle, float arg_1, float arg_2, float arg_3, int arg_4)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    return object->methods->call((char *)object + object->methods->adjust, arg_1, arg_2, arg_3, arg_4);
}
