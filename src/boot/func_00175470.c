/* func_00175470 -- 212 bytes.
 *
 * A function of the boot executable at 0x00175470; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Publishes a symbol. When the active symbol with the same name and key is of
 * kind 2 or 4 it stays and the result is 1. Otherwise the active one, if there
 * is one, is retired and func_00175358 publishes the new one.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9B268.c.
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
extern int func_00175358(DllSymbol *input);
extern int func_00184C34(const char *left, const char *right);

int func_00175470(DllSymbol *input)
{
    DllImage *image;

    for (image = D_001CD7DC; image != 0; image = image->next) {
        unsigned int remaining = image->symbol_count;
        DllSymbol *entry = image->symbols;

        for (; remaining != 0; --remaining, ++entry) {
            if (entry->active == 0)
                continue;
            if (entry->key != input->key)
                continue;
            if (func_00184C34(entry->name, input->name) != 0)
                continue;
            switch (entry->kind) {
            case 2:
            case 4:
                return 1;
            default:
                entry->active = 0;
                goto fallback;
            }
        }
    }
fallback:
    return func_00175358(input);
}
