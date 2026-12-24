/* func_00199678 -- 520 bytes.
 *
 * A function of the boot executable at 0x00199678; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks the module service to load a module from a buffer with up to 252 bytes
 * of arguments. Stores the second reply word and returns the first, or a
 * negative error when the service cannot be reached, has the wrong version or
 * fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED8028.c.
 */

typedef struct {
    char bytes[0xFC];
} ModuleArguments;

typedef struct {
    int module_or_result;
    int argument_bytes_or_reply;
    char path_or_reserved[0xFC];
    ModuleArguments arguments;
} ModuleRequest;

extern ModuleRequest D_00293200;
extern unsigned char D_00293400[];
extern int func_001994B0(void);
extern int func_001995B0(void);
extern int func_00194BF8(void *client, int command, int mode, void *request,
                        int request_size, void *reply, int reply_size,
                        void (*completion)(void *), void *argument);
extern void *func_00184704(void *destination, const void *source, unsigned int count);

int func_00199678(void *module, int length, const char *arguments, int *reply_word)
{
    if (func_001994B0() < 0) {
        return -0x10000;
    }
    if (func_001995B0() != 0) {
        return -0x10004;
    }

    /* The first request word carries the 32-bit module buffer address. */
    D_00293200.module_or_result = (int)module;
    if (arguments != 0) {
        if (length > 0xFC) {
            D_00293200.arguments = *(const ModuleArguments *)arguments;
            D_00293200.argument_bytes_or_reply = 0xFC;
        } else {
            func_00184704(D_00293200.arguments.bytes, arguments, length);
            D_00293200.argument_bytes_or_reply = length;
        }
    } else {
        D_00293200.argument_bytes_or_reply = 0;
    }

    if (func_00194BF8(D_00293400, 6, 0, &D_00293200, 0x200,
                      &D_00293200, 8, 0, 0) < 0) {
        return -0x10001;
    }

    {
        int module_status = D_00293200.module_or_result;
        *reply_word = D_00293200.argument_bytes_or_reply;
        return module_status;
    }
}
