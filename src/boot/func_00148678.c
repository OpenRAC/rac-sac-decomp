/* func_00148678 -- 188 bytes.
 *
 * A function of the boot executable at 0x00148678; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Searches an object and, recursively, the objects below it for the target.
 * Returns 0 when it is found and 37 when it is not or when the number of
 * entries cannot be read; an error from reading an entry is passed on.
 */

typedef struct Object Object;
typedef struct Entry {
    char pad_00[0x3C];
    Object *object; /* 0x3C */
} Entry;

extern int func_00148A38(Object *self, int *count, int arg2);
extern int func_00148738(Object *self, int index, int arg2, Entry **entry, int arg4);

int func_00148678(Object *self, Object *target, int arg2)
{
    int count;
    Entry *entry;
    int i, result;
    if (self == target) return 0;
    if (func_00148A38(self, &count, arg2)) return 37;
    for (i = 0; i < count; i++) {
        result = func_00148738(self, i, 0, &entry, arg2);
        if (result) return result;
        if (func_00148678(entry->object, target, arg2) == 0) return 0;
    }
    return 37;
}
