/* func_00174F60 -- 172 bytes.
 *
 * A function of the boot executable at 0x00174F60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for an active symbol with the given name and key in every loaded
 * module and returns its value, or 0 when there is none.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9AD58.c.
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

unsigned int func_00174F60(const char *name, unsigned short key)
{
    DllImage *module;
    for (module = D_001CD7DC; module != 0; module = module->next) {
        unsigned int count = module->symbol_count;
        DllSymbol *symbol = module->symbols;
        while (count != 0) {
            if (symbol->active && symbol->key == key &&
                func_00184C34(symbol->name, name) == 0)
                return symbol->value;
            ++symbol;
            --count;
        }
    }
    return 0;
}
