/* func_00175548 -- 168 bytes.
 *
 * A function of the boot executable at 0x00175548; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 1 when a loaded module already has an active symbol with the name
 * and the key of the entry, otherwise makes the entry the active one with
 * func_00175358.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9B340.c.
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
extern int func_00184C34(const char *, const char *);
extern int func_00175358(DllSymbol *);

int func_00175548(DllSymbol *entry)
{
    DllImage *module;
    for (module = D_001CD7DC; module != 0; module = module->next) {
        unsigned int count = module->symbol_count;
        DllSymbol *symbol = module->symbols;
        while (count != 0) {
            if (symbol->active && symbol->key == entry->key &&
                func_00184C34(symbol->name, entry->name) == 0)
                return 1;
            ++symbol;
            --count;
        }
    }
    return func_00175358(entry);
}
