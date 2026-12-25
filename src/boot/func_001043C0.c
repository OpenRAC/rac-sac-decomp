/* func_001043C0 -- 352 bytes.
 *
 * A function of the boot executable at 0x001043C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Thread body that loads the module of the level to launch. On first use it
 * takes the largest block that malloc gives, going down in steps of 1024 bytes
 * from the memory between the end of the program and 0x01FFB000. It then
 * loads the module file until it succeeds and passes 1 to func_00100288, or 0
 * when func_001042D0 returns 0. The argument is not used. func_001042D0 is given
 * the level, which it does not read.
 */

struct snDllModule;

extern const char *D_0019EF70[];            /* module names */
extern void *D_001AAE58;                    /* heap */
extern struct snDllModule *D_001AAE5C;
extern int D_001AAE64;                      /* size of the heap */
extern int D_001AAE78;                      /* level to launch */
extern int D_001AAE80;
extern const char D_001FB6F8[];             /* "Heap : %d\n" */
extern const char D_001FB708[];             /* "::mcp: launchThread: loading module %s\n" */
extern const char D_001FB730[];             /* "Failed to load Dll %s\n" */
extern char D_00297ACC[];                   /* end of the program */
extern void func_00100288(int value);
extern void *func_001006F8(const char *path);
extern int func_001042D0(int level);
extern int func_00175D60(struct snDllModule *module, int *pointers);
extern int func_00186368(const char *format, ...);
extern void *func_001877D8(unsigned int size);

void func_001043C0(void *arg)
{
    D_001AAE80 = 0;
    if (func_001042D0(D_001AAE78)) {
        const char *name = D_0019EF70[D_001AAE78];
        int result = 0;

        do {
            if (D_001AAE58 == 0) {
                D_001AAE64 = 0x01FFB000 - (int)D_00297ACC;
                while ((D_001AAE58 = func_001877D8(D_001AAE64)) == 0)
                    D_001AAE64 -= 1024;
                func_00186368(D_001FB6F8, D_001AAE64);
            }
            func_00186368(D_001FB708, name);
            D_001AAE5C = func_001006F8(name);
            if (D_001AAE5C != 0) {
                if (func_00175D60(D_001AAE5C, 0) != 0)
                    func_00186368(D_001FB730, name);
                else
                    result = 1;
            }
        } while (result <= 0);
        func_00100288(result);
    } else {
        func_00100288(0);
    }
}
