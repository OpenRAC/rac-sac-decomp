/* func_00145ED8 -- 124 bytes.
 *
 * A function of the boot executable at 0x00145ED8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise calls the method at offset 0x9C of the object's method table, on
 * the object moved by the adjustment stored at 0x98, with the remaining
 * arguments, and returns its result.
 */

typedef struct Object Object;

typedef struct {
    char pad_00[0x98];
    short adjust;       /* 0x98 */
    short unk_9A;
    int (*call)(void *self, int, int, int, int); /* 0x9C */
} MethodTable;

struct Object {
    char pad_00[0x18];
    MethodTable *methods; /* 0x18 */
};

extern int func_00148778(Object *handle, Object **out);

int func_00145ED8(Object *handle, int arg_1, int arg_2, int arg_3, int arg_4)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    return object->methods->call((char *)object + object->methods->adjust, arg_1, arg_2, arg_3, arg_4);
}
