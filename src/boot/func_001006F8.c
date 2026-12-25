/* func_001006F8 -- 540 bytes.
 *
 * A function of the boot executable at 0x001006F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Loads a DLL file to the start of the free memory block. Reads the 48-byte
 * header, checks its mark "SNR2" and takes the file size from it, clears the
 * whole block and reads the rest of the file behind the place of the header at
 * the next 128-byte boundary. Then it stores the header in front, works out the
 * first free 128-byte boundary after the file and the room that is left, and
 * leaves both in the scratchpad with a mark for the module. Returns the address
 * of the module, or 0 when the file cannot be opened or read or is no DLL.
 */

typedef struct {
    char magic[4];              /* 0x00 */
    int unk_04[10];
    unsigned int size;          /* 0x2C */
} DllHeader;

extern int D_001AAE58;
extern unsigned int D_001AAE60;
extern int D_001AAE64;
extern int D_001AAE68;

extern int func_00196038(const char *path, int flags, ...);
extern int func_00100670(int fd, void *buffer, int size);
extern int func_001962C8(unsigned int fd);
extern void *func_001848AC(void *dest, int value, unsigned int size);
extern void func_00190FE0(int mode);

void *func_001006F8(const char *path)
{
    DllHeader header;
    unsigned int size;
    unsigned int rest;
    unsigned int end;
    unsigned int *mark;
    char *module;
    int fd;
    int count;

    fd = func_00196038(path, 1);
    if (fd >= 0) {
        size = 0;
        if (func_00100670(fd, &header, sizeof(header)) == sizeof(header)) {
            if (header.magic[0] == 'S') {
                if (header.magic[1] == 'N') {
                    if (header.magic[2] == 'R') {
                        if (header.magic[3] == '2')
                            size = header.size;
                    }
                }
            }
        }
        if (size <= sizeof(header))
            return 0;
        rest = size - sizeof(header);
        func_001848AC((void *)D_001AAE58, 0, D_001AAE64);
        func_00190FE0(0);
        func_00190FE0(2);
        module = (char *)((D_001AAE58 + 127) & -128);
        count = func_00100670(fd, module + sizeof(header), rest);
        func_001962C8(fd);
        if (count != rest)
            return 0;
        *(DllHeader *)module = header;
        end = ((unsigned int)module + count + 127) & ~127U;
        D_001AAE60 = end;
        D_001AAE68 = (D_001AAE64 - ((int)end - D_001AAE58)) & -128;
        mark = (unsigned int *)0x70000000;
        mark[0] = 0xDEADBEEF;
        mark[1] = 1;
        *(unsigned int *)0x70000008 = end;
        *(unsigned int *)0x70000010 = D_001AAE68;
        func_00190FE0(0);
        func_00190FE0(2);
        return module;
    }
    return 0;
}
