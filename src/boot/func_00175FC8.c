/* func_00175FC8 -- 372 bytes.
 *
 * A function of the boot executable at 0x00175FC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a loaded module of format 1 to another address: unloads it, copies it,
 * checks and links the copy, runs its load callback, returns its pointer list
 * through the third argument when there is one, enters the copy in the module
 * table and tells the debugger. Returns 0, 2 for another format, or the error
 * code of the step that failed. The retail code passes the identifier of the
 * module to the message twice, as a number and as text.
 */

struct snDllModule {
    char signature[4];              /* 0x00 */
    unsigned char unknown_04[0x10];
    unsigned int id;                /* 0x14 */
    void (*loaded_callback)(void);  /* 0x18 */
    void (*unload_callback)(void);  /* 0x1C */
    int pointers;                   /* 0x20 */
    int pointer_count;              /* 0x24 */
    unsigned int alignment;         /* 0x28 */
    unsigned int size;              /* 0x2C */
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
extern int func_001757B0(struct snDllModule *module, unsigned int base);
extern int func_00175BA0(unsigned int id, struct snDllModule *module);
extern int func_00175EA8(struct snDllModule *module);
extern void func_00176368(void);
extern int func_00176378(void);
extern void func_00176358(void);
extern void *func_00184704(void *destination, const void *source, unsigned int size);
extern int func_00186368(const char *format, ...);

int func_00175FC8(struct snDllModule *destination, struct snDllModule *module, int *pointers)
{
    int error;
    int index;

    if (pointers)
        *pointers = 0;
    if (module->signature[3] != '1')
        return 2;
    error = func_00175EA8(module);
    if (error)
        return error;
    func_00184704(destination, module, module->size);
    error = func_00174F08(destination);
    if (error)
        return error;
    func_00176368();
    error = func_001757B0(destination, (unsigned int)destination - (unsigned int)module);
    if (error) {
        func_00176378();
        return error;
    }
    if (destination->loaded_callback)
        destination->loaded_callback();
    if (pointers)
        *pointers = destination->pointers;
    index = func_00175BA0(destination->id, destination);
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
    return 0;
}
