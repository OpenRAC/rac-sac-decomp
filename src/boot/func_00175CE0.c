/* func_00175CE0 -- 124 bytes.
 *
 * A function of the boot executable at 0x00175CE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Empties the registry of loaded DLLs and writes its check word, copies one
 * word of the main program's DLL header to the caller when a pointer is given,
 * and sets the active flag of every symbol in the first module: 0 for kinds 0
 * and 1, 1 for kinds 2 to 4. Returns 0, or 7 when a symbol has an unknown
 * kind.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/snInitDllSystem.c.
 */

typedef struct DllSymbol {
    const char *name;
    unsigned int value;
    unsigned short key;
    unsigned char kind;
    unsigned char active;
} DllSymbol;

struct snDllModule {
    unsigned int signature;
    struct DllFixup *fixups;
    unsigned int fixup_count;
    DllSymbol *symbols;
    unsigned int symbol_count;
    int id;
    void (*loaded_callback)(void);
    void (*unload_callback)(void);
    int result;
};

struct snDllRegistry {
    unsigned int count;
    unsigned int count_check;
};

extern struct snDllRegistry D_001CA7D0;
extern struct snDllModule D_001D7780;
extern struct snDllModule *D_001CD7DC;

int func_00175CE0(int *result)
{
    DllSymbol *symbol;
    unsigned int left;

    D_001CA7D0.count = 0;
    D_001CA7D0.count_check = 0x31415926;
    if (result)
        *result = D_001D7780.result;
    symbol = D_001CD7DC->symbols;
    for (left = D_001CD7DC->symbol_count; left != 0; left--) {
        switch (symbol->kind) {
        default:
            return 7;
        case 0:
        case 1:
            symbol->active = 0;
            break;
        case 2:
        case 3:
        case 4:
            symbol->active = 1;
            break;
        }
        symbol++;
    }
    return 0;
}
