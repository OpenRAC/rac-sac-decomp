/* func_00199C88 -- 548 bytes.
 *
 * A function of the boot executable at 0x00199C88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a module path and up to 252 bytes of arguments to the module service
 * with the given command. Stores the second reply word and returns the first,
 * or a negative error when the service cannot be reached, has the wrong
 * version or fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED8590.c.
 */

typedef struct {
    char bytes[0xFC];
} ModuleArguments;

typedef struct {
    int argument_bytes_or_result;
    int reply;                      /* 0x04 */
    char path[0xFC];                /* 0x08 */
    ModuleArguments arguments;      /* 0x104 */
} ModuleRequest;

extern ModuleRequest D_00293200;
extern unsigned char D_00293400[];
extern int func_001994B0(void);
extern int func_001995B0(void);
extern int func_00194BF8(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);
extern void *func_00184704(void *destination, const void *source, unsigned int size);
extern char *func_00185360(char *destination, const char *source, unsigned int size);

int func_00199C88(const char *path, int length, const char *arguments, int *reply, int command)
{
    int result;

    if (func_001994B0() < 0)
        return -0x10000;
    if (func_001995B0() != 0)
        return -0x10004;
    func_00185360(D_00293200.path, path, 0xFC);
    D_00293200.path[0xFB] = 0;
    if (arguments != 0) {
        if (length > 0xFC) {
            D_00293200.arguments = *(const ModuleArguments *)arguments;
            D_00293200.argument_bytes_or_result = 0xFC;
        } else {
            func_00184704(D_00293200.arguments.bytes, arguments, length);
            D_00293200.argument_bytes_or_result = length;
        }
    } else {
        D_00293200.arguments.bytes[0] = 0;
        D_00293200.argument_bytes_or_result = 0;
    }
    if (func_00194BF8(D_00293400, command, 0, &D_00293200, 0x200, &D_00293200, 8, 0, 0) < 0)
        return -0x10001;
    result = D_00293200.argument_bytes_or_result;
    *reply = D_00293200.reply;
    return result;
}
