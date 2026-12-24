/* func_001398B0 -- 80 bytes.
 *
 * A function of the boot executable at 0x001398B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and reads its field at 0x984
 * into *value. Returns the error code when the handle is not valid, 37 when
 * value is null, otherwise 0.
 */

typedef struct Object {
    char pad_000[0x984];
    int unk_984; /* 0x984 */
} Object;

extern int func_0015B460(void *handle, Object **out);

static __inline__ int GetUnk984(Object *object, int *value)
{
    if (!value) return 37;
    *value = object->unk_984;
    return 0;
}

int func_001398B0(void *handle, int *value)
{
    Object *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return GetUnk984(object, value);
}
