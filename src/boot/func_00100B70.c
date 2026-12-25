/* func_00100B70 -- 268 bytes.
 *
 * A function of the boot executable at 0x00100B70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Loads a module into the I/O processor. Prints the reason of a failure and
 * tries again until the module is loaded. The executable tests the result a
 * second time at the end of the loop.
 */

extern const char D_001FAE80[];
extern const char D_001FAE98[];
extern const char D_001FAEC0[];
extern const char D_001FAED8[];
extern const char D_001FAF00[];
extern unsigned int func_00199ED0(void *path, int size, void *arguments, void *result);
extern int func_00186368(const char *format, ...);

void func_00100B70(const char *path)
{
    int result;
    int id;

    do {
        id = func_00199ED0((void *)path, 0, 0, &result);
        if (id < 0) {
            func_00186368(D_001FAE80, path);
            if (id == -0x10000)
                func_00186368(D_001FAE98);
            else if (id == -0x10001)
                func_00186368(D_001FAEC0);
            else if (id == -0x10004)
                func_00186368(D_001FAED8);
            else
                func_00186368(D_001FAF00, id);
        }
    } while (id < 0);
}
