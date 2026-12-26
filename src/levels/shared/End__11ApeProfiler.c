/* End__11ApeProfiler -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the last open event of the profiler and keeps the time it took. The retail code also
 * clears the record of the current time just before it fills it.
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

typedef struct ApeProfilerEvent {
    char name[0x40];            /* 0x00 */
    unsigned int id;            /* 0x40 */
    ApeProfilerTick start;      /* 0x48 */
    ApeProfilerTick elapsed;    /* 0x58 */
    ApeProfilerTick children;   /* 0x68 */
    unsigned int parent;        /* 0x78 */
    unsigned int depth;         /* 0x7C */
    unsigned char open;         /* 0x80 */
    float fraction;             /* 0x84 */
} ApeProfilerEvent; /* 0x88 bytes */

extern ApeProfilerEvent _11ApeProfiler$s_event[];

extern unsigned int _11ApeProfiler$s_lastOpenEvent;
extern int _11ApeProfiler$s_currentlyOpen;

static __inline__ void ClearTick(ApeProfilerTick *tick)
{
    tick->time = 0;
    tick->frame = 0;
}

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

extern unsigned long GetMax__8ApeTimer(void);

/* The cycle counter can start again from zero between the two times. */
static __inline__ unsigned long GetElapsed(unsigned long start, unsigned long stop)
{
    if (start < stop) {
        return stop - start;
    }
    return stop + (GetMax__8ApeTimer() - start);
}

static __inline__ void SetFrameDifference(unsigned int *out, unsigned int start, unsigned int stop)
{
    *out = stop - start;
}

static __inline__ void SetTickDifference(ApeProfilerTick *out, const ApeProfilerTick *start, const ApeProfilerTick *stop)
{
    if (_11ApeProfiler$s_timingMode == 0) {
        out->time = GetElapsed(start->time, stop->time);
    } else {
        out->time = stop->time - start->time;
    }
    SetFrameDifference(&out->frame, start->frame, stop->frame);
}

void End__11ApeProfiler(void)
{
    ApeProfilerTick now;

    ClearTick(&now);
    GetTick(&now);
    SetTickDifference(&_11ApeProfiler$s_event[_11ApeProfiler$s_lastOpenEvent].elapsed,
        &_11ApeProfiler$s_event[_11ApeProfiler$s_lastOpenEvent].start, &now);
    _11ApeProfiler$s_event[_11ApeProfiler$s_lastOpenEvent].open = 0;
    _11ApeProfiler$s_currentlyOpen--;
    _11ApeProfiler$s_lastOpenEvent = _11ApeProfiler$s_event[_11ApeProfiler$s_lastOpenEvent].parent;
}
