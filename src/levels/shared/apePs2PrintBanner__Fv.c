/* apePs2PrintBanner__Fv -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the compiler and library versions and the size of the program, its code
 * and its data, and keeps the sizes in the platform globals.
 */

struct PlatformGlobals {
    char pad_000[0x440];
    int totalSize;      /* 0x440 */
    int codeSize;       /* 0x444 */
    int dataSize;       /* 0x448 */
};

extern struct PlatformGlobals gplatformGlobals;
extern char ENTRYPOINT[];
extern char _end[];
extern char _text_start[];
extern char _text_end[];
extern char _data_start[];
extern char _data_end[];
extern const char D_FE_00131DD0[];
extern int printf(const char *fmt, ...);

static __inline__ int PrintRange(const char *fmt, char *start, char *end)
{
    int size = end - start;

    printf(fmt, start, end, size / 1024);
    return size;
}

void apePs2PrintBanner__Fv(void)
{
    int totalSize;
    int codeSize;
    int dataSize;

    printf("\n\n\n\n");
    printf(D_FE_00131DD0);
    printf("Versions:GNU:%d.%d  Ps2Lib:%x\n", 2, 95, 0x3100);
    totalSize = PrintRange("Total: 0x%x-0x%x (%dk)\n", ENTRYPOINT, _end);
    codeSize = PrintRange(" Code: 0x%x-0x%x (%dk)\n", _text_start, _text_end);
    dataSize = PrintRange(" Data: 0x%x-0x%x (%dk)\n", _data_start, _data_end);
    printf(D_FE_00131DD0);
    gplatformGlobals.totalSize = totalSize;
    gplatformGlobals.codeSize = codeSize;
    gplatformGlobals.dataSize = dataSize;
}
