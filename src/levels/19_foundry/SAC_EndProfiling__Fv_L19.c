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
extern const char D_L19_002A01F0[];
extern const char D_L19_002A01F8[];
extern const char D_L19_002A0230[];
extern const char D_L19_002A0280[];
extern const char D_L19_002A0290[];
extern const char D_L19_002A02A8[];
extern const char D_L19_002A02B8[];
extern const char D_L19_002A02C8[];
extern const char D_L19_002A0300[];
extern const char D_L19_002A0320[];
extern const char D_L19_002A0348[];
extern const char D_L19_002A0360[];
extern char _stack_size[];
extern char _stack[];
extern char D_L19_00000000[];
extern char func_L19_258E68[];
extern char D_L19_00258E68[];
extern char D_L19_004247D7[];
static __inline__ void SetPrintLog(unsigned char on) { _11ApeProfiler$s_PrintLog = on; }

static __inline__ void StopIfRunning(unsigned char running)
{
    if (running) {
        StopProfiling__11ApeProfiler();
    }
}

void SAC_EndProfiling__Fv(void)
{
    const char *config = D_L19_002A01F0;
    unsigned int total;
    unsigned int code;
    unsigned int data;
    int budget;
    int over;
    unsigned int stackSize;
    char *stack;

    printf(D_L19_002A01F8);
    printf(D_L19_002A0230);
    printf(D_L19_002A0280, config);
    printf(D_L19_002A0290, D_L19_002A02A8, D_L19_002A02B8);
    printf(D_L19_002A0230);
    stackSize = (unsigned int)_stack_size;
    stack = _stack;
    printf(D_L19_002A02C8, gplatformGlobals.mcpSize >> 10, gplatformGlobals.mcpCode >> 10,
           gplatformGlobals.mcpData >> 10, stackSize >> 10, stack);
    total = D_L19_004247D7 - D_L19_00000000;
    data = D_L19_004247D7 - D_L19_00258E68;
    code = func_L19_258E68 - D_L19_00000000;
    printf(D_L19_002A0300, total >> 10, code >> 10, data >> 10);
    gplatformGlobals.used += total;
    gplatformGlobals.free -= total;
    printf(D_L19_002A0320, gplatformGlobals.used >> 10);
    budget = 30 * 1024 * 1024;
    over = gplatformGlobals.used - budget;
    if (over > 0) {
        printf(D_L19_002A0348, over / 1024);
    } else {
        printf(D_L19_002A0360, -over / 1024);
    }
    printf(D_L19_002A0230);
    if (_11ApeProfiler$s_profiling) {
        SetPrintLog(1);
    }
    StopIfRunning(_11ApeProfiler$s_profiling);
    printf(D_L19_002A0230);
}
