/* SAC_EndProfiling__Fv -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the memory report that follows a level load: build, launcher and
 * level module sizes, total used and how far it is from the 30 MB of the retail
 * console; the loading profile is then closed. The bounds of the level module
 * are the section bounds given by its linker.
 */

typedef union PlatformFlags {
    struct {
        unsigned long low : 32;
        unsigned char f32 : 1;
        unsigned char f33 : 1;
        unsigned char f34 : 1;
        unsigned char f35 : 1;
        unsigned char f36 : 1;
        unsigned char f37 : 1;
        unsigned char f38 : 1;
        unsigned char f39 : 1;
    } bits;
    unsigned long all;
} PlatformFlags;

typedef struct PlatformGlobals {
    char pad_000[0x434];
    int displayMode;                        /* 0x434 */
    PlatformFlags flags;                    /* 0x438 */
    unsigned int mcpSize;                   /* 0x440 */
    unsigned int mcpCode;                   /* 0x444 */
    unsigned int mcpData;                   /* 0x448 */
    unsigned int used;                      /* 0x44C */
    unsigned int free;                      /* 0x450 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern int printf(const char *fmt, ...);
extern void StopProfiling__11ApeProfiler(void);
extern unsigned char _11ApeProfiler$s_profiling;
extern unsigned char _11ApeProfiler$s_PrintLog;
extern const char D_L23_0022D370[];
extern const char D_L23_0022D378[];
extern const char D_L23_0022D3B0[];
extern const char D_L23_0022D400[];
extern const char D_L23_0022D410[];
extern const char D_L23_0022D428[];
extern const char D_L23_0022D438[];
extern const char D_L23_0022D448[];
extern const char D_L23_0022D480[];
extern const char D_L23_0022D4A0[];
extern const char D_L23_0022D4C8[];
extern const char D_L23_0022D4E0[];
extern char _stack_size[];
extern char _stack[];
extern char D_L23_00000000[];
extern char func_L23_1EE0C8[];
extern char D_L23_001EE0C8[];
extern char D_L23_003A1E47[];
static __inline__ void SetPrintLog(unsigned char on) { _11ApeProfiler$s_PrintLog = on; }

static __inline__ void StopIfRunning(unsigned char running)
{
    if (running) {
        StopProfiling__11ApeProfiler();
    }
}

void SAC_EndProfiling__Fv(void)
{
    const char *config = D_L23_0022D370;
    unsigned int total;
    unsigned int code;
    unsigned int data;
    int budget;
    int over;
    unsigned int stackSize;
    char *stack;

    printf(D_L23_0022D378);
    printf(D_L23_0022D3B0);
    printf(D_L23_0022D400, config);
    printf(D_L23_0022D410, D_L23_0022D428, D_L23_0022D438);
    printf(D_L23_0022D3B0);
    stackSize = (unsigned int)_stack_size;
    stack = _stack;
    printf(D_L23_0022D448, gplatformGlobals.mcpSize >> 10, gplatformGlobals.mcpCode >> 10,
           gplatformGlobals.mcpData >> 10, stackSize >> 10, stack);
    total = D_L23_003A1E47 - D_L23_00000000;
    data = D_L23_003A1E47 - D_L23_001EE0C8;
    code = func_L23_1EE0C8 - D_L23_00000000;
    printf(D_L23_0022D480, total >> 10, code >> 10, data >> 10);
    gplatformGlobals.used += total;
    gplatformGlobals.free -= total;
    printf(D_L23_0022D4A0, gplatformGlobals.used >> 10);
    budget = 30 * 1024 * 1024;
    over = gplatformGlobals.used - budget;
    if (over > 0) {
        printf(D_L23_0022D4C8, over / 1024);
    } else {
        printf(D_L23_0022D4E0, -over / 1024);
    }
    printf(D_L23_0022D3B0);
    if (_11ApeProfiler$s_profiling) {
        SetPrintLog(1);
    }
    StopIfRunning(_11ApeProfiler$s_profiling);
    printf(D_L23_0022D3B0);
}
