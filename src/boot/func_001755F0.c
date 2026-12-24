/* func_001755F0 -- 448 bytes.
 *
 * A function of the boot executable at 0x001755F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Chooses another definition for a symbol. A definition of kind 2 or 4 is
 * made active at once, else the first one of kind 3. When there is none, the
 * corrections of the modules that refer to the symbol are passed to
 * func_001752D0. Returns 0 when a correction fails, otherwise 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9B3E8.c.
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
extern int func_001752D0(const struct DllFixup *entry, unsigned int count,
                         unsigned int index);

int func_001755F0(const char *name, unsigned short key)
{
    DllImage *bank;
    DllSymbol *entry;
    DllSymbol *fallback = 0;
    unsigned int left;

    for (bank = D_001CD7DC; bank != 0; bank = bank->next) {
        for (entry = bank->symbols, left = bank->symbol_count; left != 0; ++entry, --left) {
            if (entry->key == key && func_00184C34(entry->name, name) == 0) {
                switch (entry->kind) {
                case 2:
                case 4:
                    return func_00175358(entry);
                case 3:
                    if (fallback == 0)
                        fallback = entry;
                    break;
                }
            }
        }
    }
    if (fallback != 0)
        return func_00175358(fallback);

    for (bank = D_001CD7DC; bank != 0; bank = bank->next) {
        for (entry = bank->symbols, left = bank->symbol_count; left != 0; ++entry, --left) {
            if (entry->key == key && func_00184C34(entry->name, name) == 0 &&
                (entry->kind == 1 || entry->kind == 3)) {
                if (func_001752D0(bank->fixups, bank->fixup_count,
                                  entry - bank->symbols) == 0)
                    return 0;
                break;
            }
        }
    }
    return 1;
}
