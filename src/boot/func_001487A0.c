/* func_001487A0 -- 188 bytes.
 *
 * A function of the boot executable at 0x001487A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * With a true third argument, asks for the number of entries and makes one
 * virtual call for each; the entry pointer is null for every call, because
 * the retail code never fetches an entry. Then calls the object's callback,
 * if there is one, on the part at offset 0x1C, whose first word is set to
 * the object, and returns its result, otherwise 0.
 */

typedef struct Object Object;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int arg1, int arg2);
} Method;
struct Object {
    char pad_00[0x18];
    Method *methods; /* 0x18 */
    Object *owner;   /* 0x1C */
    char pad_20[0x74];
    int (*callback)(Object **part, int arg1); /* 0x94 */
};

extern int func_00148A38(Object *self, int *count, int arg2);

static __inline__ void ClearEntry(Object **entry)
{
    *entry = 0;
}

int func_001487A0(Object *self, int arg1, int arg2)
{
    if (arg2) {
        int count = 0;
        int i, result;
        result = func_00148A38(self, &count, 1);
        if (result) return result;
        for (i = 0; i < count; i++) {
            Object *entry;
            ClearEntry(&entry);
            entry->methods[5].call((char *)entry + entry->methods[5].delta, arg1, 1);
        }
    }
    if (!self->callback) return 0;
    self->owner = self;
    return self->callback(&self->owner, arg1);
}
