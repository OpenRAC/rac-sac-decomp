/* func_00175D60 -- 324 bytes.
 *
 * A function of the boot executable at 0x00175D60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finishes the load of a module: checks it, links its symbols, enters it in the
 * module table, returns its pointer list, if it has one, through the second
 * argument, tells the debugger and runs the load callback of the module.
 * Returns 0, or the error code of the step that failed. The retail code passes
 * the identifier of the module to the message twice, as a number and as text.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/snDllLoaded.c.
 */

struct snDllModule {
    unsigned char unknown_00[0x14];
    unsigned int id;                /* 0x14 */
    void (*loaded_callback)(void);  /* 0x18 */
    void (*unload_callback)(void);  /* 0x1C */
    int pointers;                   /* 0x20 */
    int pointer_count;              /* 0x24 */
};

struct snDllLoadRecord {
    unsigned int id;
    struct snDllModule *module;
    unsigned int check;
};

struct snDllRegistry {
    unsigned int count;
    unsigned int count_check;
    struct snDllLoadRecord records[1024];
};

extern int D_001CD7D8;
extern struct snDllRegistry D_001CA7D0;
extern const char D_002037A8[]; /* "###DLL:Loaded %08x %08x %08x %08x %s\n" */
extern int func_00174F08(struct snDllModule *module);
extern int func_001757B0(struct snDllModule *module, struct snDllModule *base);
extern int func_00175BA0(unsigned int id, struct snDllModule *module);
extern void func_00176368(void);
extern int func_00176378(void);
extern void func_00176358(void);
extern int func_00186368(const char *format, ...);

int func_00175D60(struct snDllModule *module, int *pointers)
{
    int error;
    int index;

    if (pointers)
        *pointers = 0;
    error = func_00174F08(module);
    if (error)
        return error;
    func_00176368();
    error = func_001757B0(module, module);
    if (error) {
        func_00176378();
        return error;
    }
    if (pointers && module->pointer_count)
        *pointers = module->pointers;
    index = func_00175BA0(module->id, module);
    error = (index >= 0) ? 0 : 6;
    func_00176378();
    if (error)
        return error;
    if (D_001CD7D8 == 0)
        func_00176358();
    else if (D_001CD7D8 == 1)
        func_00186368(D_002037A8, index, D_001CA7D0.records[index].id,
                      D_001CA7D0.records[index].module,
                      D_001CA7D0.records[index].check,
                      D_001CA7D0.records[index].id);
    if (module->loaded_callback)
        module->loaded_callback();
    return 0;
}
