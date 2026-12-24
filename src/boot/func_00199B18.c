/* func_00199B18 -- 160 bytes.
 *
 * A function of the boot executable at 0x00199B18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a module name of up to 251 characters to the module service with
 * command 9 and returns the reply word, or a negative error when the service
 * cannot be reached, has the wrong version or fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifSearchModuleByName.c.
 */

typedef struct {
    int result;
    int unk_04;
    char name[0xFC];                /* 0x08 */
    char arguments[0xFC];           /* 0x104 */
} ModuleRequest;

extern ModuleRequest D_00293200;
extern char D_00293400[];
extern int func_001994B0(void);
extern int func_001995B0(void);
extern char *func_00185360(char *dst, const char *src, unsigned int n);
extern int func_00194BF8(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *end_func, void *end_data);

int func_00199B18(const char *name) {
    if (func_001994B0() < 0) return 0xFFFF0000;
    if (func_001995B0() != 0) return 0xFFFEFFFC;
    func_00185360(D_00293200.name, name, 0xFC);
    D_00293200.name[0xFB] = 0;
    if (func_00194BF8(D_00293400, 9, 0, &D_00293200, 0x200, &D_00293200, 4, 0, 0) < 0) return 0xFFFEFFFF;
    return D_00293200.result;
}
