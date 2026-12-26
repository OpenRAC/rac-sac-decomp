/* StartProfiling__11ApeProfilerQ211ApeProfiler9ETimeMode -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the profiler with the given source of time.
 */

/* Reads the cycle counter of the processor. The assembler must not add a wait after it. */
static __inline__ unsigned int EeCycles(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tmfc0 %0,$9\n\t.set reorder" : "=r"(r));
    return r;
}

typedef struct ApeProfilerTick {
    unsigned long time;         /* 0x00 */
    unsigned int frame;         /* 0x08 */
} ApeProfilerTick;

typedef struct PlatformGlobals {
    int unk_000[0x10B];
    unsigned int time;          /* 0x42C */
    int unk_430[7];
    unsigned int frame;         /* 0x44C */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern int _11ApeProfiler$s_timingMode;
extern unsigned int _11ApeProfiler$s_lastOpenEvent;
extern unsigned char _11ApeProfiler$s_profiling;
extern unsigned int _11ApeProfiler$s_curHistory;
extern unsigned int _11ApeProfiler$s_curEvent;
extern int _11ApeProfiler$s_currentlyOpen;
extern ApeProfilerTick _11ApeProfiler$s_startTime;

/* The time comes from the cycle counter of the processor or from the platform. */
static __inline__ void GetTick(ApeProfilerTick *tick)
{
    if (_11ApeProfiler$s_timingMode == 0) {
        tick->time = EeCycles();
    } else {
        tick->time = gplatformGlobals.time;
    }
    tick->frame = gplatformGlobals.frame;
}

void StartProfiling__11ApeProfilerQ211ApeProfiler9ETimeMode(int timingMode)
{
    _11ApeProfiler$s_curEvent = 0;
    _11ApeProfiler$s_lastOpenEvent = 0xFFFFFFFF;
    _11ApeProfiler$s_profiling = 1;
    _11ApeProfiler$s_currentlyOpen = 0;
    _11ApeProfiler$s_curHistory = 0;
    _11ApeProfiler$s_timingMode = timingMode;
    GetTick(&_11ApeProfiler$s_startTime);
}
