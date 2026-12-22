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
extern const char D_L13_002844F0[];
extern const char D_L13_002844F8[];
extern const char D_L13_00284530[];
extern const char D_L13_00284580[];
extern const char D_L13_00284590[];
extern const char D_L13_002845A8[];
extern const char D_L13_002845B8[];
extern const char D_L13_002845C8[];
extern const char D_L13_00284600[];
extern const char D_L13_00284620[];
extern const char D_L13_00284648[];
extern const char D_L13_00284660[];
extern char _stack_size[];
extern char _stack[];
extern char D_L13_00000000[];
extern char func_L13_23FF88[];
extern char D_L13_0023FF88[];
extern char D_L13_00405CD7[];
static __inline__ void SetPrintLog(unsigned char on) { _11ApeProfiler$s_PrintLog = on; }

static __inline__ void StopIfRunning(unsigned char running)
{
    if (running) {
        StopProfiling__11ApeProfiler();
    }
}

void SAC_EndProfiling__Fv(void)
{
    const char *config = D_L13_002844F0;
    unsigned int total;
    unsigned int code;
    unsigned int data;
    int budget;
    int over;
    unsigned int stackSize;
    char *stack;

    printf(D_L13_002844F8);
    printf(D_L13_00284530);
    printf(D_L13_00284580, config);
    printf(D_L13_00284590, D_L13_002845A8, D_L13_002845B8);
    printf(D_L13_00284530);
    stackSize = (unsigned int)_stack_size;
    stack = _stack;
    printf(D_L13_002845C8, gplatformGlobals.mcpSize >> 10, gplatformGlobals.mcpCode >> 10,
           gplatformGlobals.mcpData >> 10, stackSize >> 10, stack);
    total = D_L13_00405CD7 - D_L13_00000000;
    data = D_L13_00405CD7 - D_L13_0023FF88;
    code = func_L13_23FF88 - D_L13_00000000;
    printf(D_L13_00284600, total >> 10, code >> 10, data >> 10);
    gplatformGlobals.used += total;
    gplatformGlobals.free -= total;
    printf(D_L13_00284620, gplatformGlobals.used >> 10);
    budget = 30 * 1024 * 1024;
    over = gplatformGlobals.used - budget;
    if (over > 0) {
        printf(D_L13_00284648, over / 1024);
    } else {
        printf(D_L13_00284660, -over / 1024);
    }
    printf(D_L13_00284530);
    if (_11ApeProfiler$s_profiling) {
        SetPrintLog(1);
    }
    StopIfRunning(_11ApeProfiler$s_profiling);
    printf(D_L13_00284530);
}
