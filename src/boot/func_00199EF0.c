/* func_00199EF0 -- 260 bytes.
 *
 * A function of the boot executable at 0x00199EF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends the given command to the module service, probably to load a section of
 * a program file. Sends the path and the section name, each cut at 251 characters.
 * Stores the first two reply words, taken as the start address and the global
 * pointer, in the output. Returns 0, or a negative error when the service cannot be
 * reached, has the wrong version, fails or reports a start address of 0.
 */

typedef struct {
    int start;
    int global_pointer;
} ProgramInfo;

typedef struct {
    ProgramInfo info;
    char path[0xFC];                /* 0x008 */
    char section[0xFC];             /* 0x104 */
} ProgramRequest;

extern ProgramRequest D_00293200;
extern unsigned char D_00293400[];
extern int func_001994B0(void);
extern int func_001995B0(void);
extern int func_00194BF8(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);
extern char *func_00185360(char *destination, const char *source, unsigned int size);

int func_00199EF0(const char *path, const char *section, ProgramInfo *output, int command)
{
    if (func_001994B0() < 0)
        return -0x10000;
    if (func_001995B0() != 0)
        return -0x10004;
    func_00185360(D_00293200.path, path, 0xFC);
    D_00293200.path[0xFB] = 0;
    func_00185360(D_00293200.section, section, 0xFC);
    D_00293200.section[0xFB] = 0;
    if (func_00194BF8(D_00293400, command, 0, &D_00293200, sizeof(D_00293200),
                      &D_00293200, 0x10, 0, 0) < 0)
        return -0x10001;
    if (D_00293200.info.start == 0)
        return -0x10003;
    output->start = D_00293200.info.start;
    output->global_pointer = D_00293200.info.global_pointer;
    return 0;
}
