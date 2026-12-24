/* func_00175EA8 -- 288 bytes.
 *
 * A function of the boot executable at 0x00175EA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Unlinks a loaded module from the module list, calls its unload callback,
 * removes it from the table, rebinds the active symbols it exported, flushes the
 * caches and tells the debugger. Returns 0, 5 when the module is not in the
 * list, or 11 when it has no table entry.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/snDllUnload.c.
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
    char pad20[0x10];
    struct snDllModule *next;
};

extern struct snDllModule *D_001CD7DC;
extern int D_001CD7D8;
extern const char D_002037D0[]; /* "###DLL:Unloaded %08x\n" */
extern int func_00175C88(struct snDllModule *module);
extern int func_001755F0(const char *name, unsigned short key);
extern void func_00176368(void);
extern int func_00176378(void);
extern void func_00176358(void);
extern void func_00176318(void);
extern int func_00186368(const char *format, ...);

int func_00175EA8(struct snDllModule *module)
{
    struct snDllModule **link;
    DllSymbol *symbol;
    unsigned int left;
    int index;

    for (link = &D_001CD7DC; *link != 0; link = &(*link)->next) {
        if (*link == module)
            break;
    }
    if (*link == 0)
        return 5;
    *link = (*link)->next;
    if (module->unload_callback)
        module->unload_callback();
    index = func_00175C88(module);
    if (index < 0)
        return 11;
    func_00176368();
    for (symbol = module->symbols, left = module->symbol_count; left != 0; ++symbol, --left) {
        if (symbol->active)
            func_001755F0(symbol->name, symbol->key);
    }
    func_00176318();
    func_00176378();
    if (D_001CD7D8 == 0)
        func_00176358();
    else if (D_001CD7D8 == 1)
        func_00186368(D_002037D0, index);
    return 0;
}
