/* func_001994B0 -- 256 bytes.
 *
 * A function of the boot executable at 0x001994B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Connects to the module service of the I/O processor on the first call, with
 * a delay between attempts, and reads the 4-byte version text of the service.
 * Returns 0, -1 when the binding fails or -0x10001 when the version call
 * fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED7E98.c.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    void *server;                   /* 0x24 */
} SifClient;

typedef struct {
    char bytes[4];
} ModuleSignature;

extern int D_001D01C0;
extern SifClient D_00293400;
extern ModuleSignature D_00293200;
extern ModuleSignature D_00293428;
extern int func_00194A18(SifClient *client, int service, int mode);
extern int func_00194BF8(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);

int func_001994B0(void)
{
    int delay;

    if (D_001D01C0 < 0) {
        for (;;) {
            if (func_00194A18(&D_00293400, 0x80000006, 0) < 0)
                return -1;
            if (D_00293400.server != 0) {
                D_001D01C0 = 0;
                if (func_00194BF8(&D_00293400, 0xFF, 0, 0, 0, &D_00293200, 4, 0, 0) < 0)
                    return -0x10001;
                D_00293428 = D_00293200;
                return 0;
            }
            /* Wait before the next attempt. */
            for (delay = 0x100000; delay-- != 0; ) {
            }
        }
    }
    return 0;
}
