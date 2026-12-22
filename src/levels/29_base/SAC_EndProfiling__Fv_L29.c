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
extern const char D_L29_002A61F0[];
extern const char D_L29_002A61F8[];
extern const char D_L29_002A6230[];
extern const char D_L29_002A6280[];
extern const char D_L29_002A6290[];
extern const char D_L29_002A62A8[];
extern const char D_L29_002A62B8[];
extern const char D_L29_002A62C8[];
extern const char D_L29_002A6300[];
extern const char D_L29_002A6320[];
extern const char D_L29_002A6348[];
extern const char D_L29_002A6360[];
extern char _stack_size[];
extern char _stack[];
extern char D_L29_00000000[];
extern char func_L29_25F890[];
extern char D_L29_0025F890[];
extern char D_L29_00429D9F[];
static __inline__ void SetPrintLog(unsigned char on) { _11ApeProfiler$s_PrintLog = on; }

static __inline__ void StopIfRunning(unsigned char running)
{
    if (running) {
        StopProfiling__11ApeProfiler();
    }
}

void SAC_EndProfiling__Fv(void)
{
    const char *config = D_L29_002A61F0;
    unsigned int total;
    unsigned int code;
    unsigned int data;
    int budget;
    int over;
    unsigned int stackSize;
    char *stack;

    printf(D_L29_002A61F8);
    printf(D_L29_002A6230);
    printf(D_L29_002A6280, config);
    printf(D_L29_002A6290, D_L29_002A62A8, D_L29_002A62B8);
    printf(D_L29_002A6230);
    stackSize = (unsigned int)_stack_size;
    stack = _stack;
    printf(D_L29_002A62C8, gplatformGlobals.mcpSize >> 10, gplatformGlobals.mcpCode >> 10,
           gplatformGlobals.mcpData >> 10, stackSize >> 10, stack);
    total = D_L29_00429D9F - D_L29_00000000;
    data = D_L29_00429D9F - D_L29_0025F890;
    code = func_L29_25F890 - D_L29_00000000;
    printf(D_L29_002A6300, total >> 10, code >> 10, data >> 10);
    gplatformGlobals.used += total;
    gplatformGlobals.free -= total;
    printf(D_L29_002A6320, gplatformGlobals.used >> 10);
    budget = 30 * 1024 * 1024;
    over = gplatformGlobals.used - budget;
    if (over > 0) {
        printf(D_L29_002A6348, over / 1024);
    } else {
        printf(D_L29_002A6360, -over / 1024);
    }
    printf(D_L29_002A6230);
    if (_11ApeProfiler$s_profiling) {
        SetPrintLog(1);
    }
    StopIfRunning(_11ApeProfiler$s_profiling);
    printf(D_L29_002A6230);
}
