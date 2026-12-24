/* func_00175358 -- 276 bytes.
 *
 * A function of the boot executable at 0x00175358; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Marks a symbol as active and applies its value to the matching references
 * of every loaded module. Returns 0 when a correction fails, otherwise 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9B150.c.
 */

typedef struct DllSymbol {
    const char *name;
    unsigned int value;
    unsigned short key;
    unsigned char kind;
    unsigned char active;
} DllSymbol;

typedef struct DllImage {
    unsigned int signature;
    struct DllFixup *fixups;
    unsigned int fixup_count;
    DllSymbol *symbols;
    unsigned int symbol_count;
    unsigned char unknown_14[0x1c];
    struct DllImage *next;
} DllImage;

extern DllImage *D_001CD7DC;
extern int func_00184C34(const char *left, const char *right);
extern int func_00175218(const struct DllFixup *entries, unsigned int count,
                         unsigned int selector, unsigned int base);

int func_00175358(DllSymbol *query)
{
    DllImage *object;
    const char *name;
    unsigned int key;
    unsigned int value;

    query->active = 1;
    key = query->key;
    value = query->value;
    name = query->name;
    for (object = D_001CD7DC; object != 0; object = object->next) {
        unsigned int remaining = object->symbol_count;
        DllSymbol *symbol = object->symbols;
        if (remaining != 0) {
            do {
                if (symbol->key == key && func_00184C34(symbol->name, name) == 0 &&
                    (symbol->kind == 1 || symbol->kind == 3)) {
                    if (func_00175218(object->fixups, object->fixup_count,
                                      symbol - object->symbols, value) == 0)
                        return 0;
                    break;
                }
                symbol++;
            } while (--remaining != 0);
        }
    }
    return 1;
}
