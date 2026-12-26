/* StopProfiling__11ApeProfiler -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the profiler: the time since its start gives either the share of each event, with a
 * log when one takes more than a set percentage, or the time of the children of each event and the
 * history.
 * The retail code also clears the records of the current time and of the elapsed time just before it
 * fills them.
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
} ApeProfilerEvent;             /* 0x88 bytes */

extern ApeProfilerEvent _11ApeProfiler$s_event[];

extern unsigned int _11ApeProfiler$s_curEvent;
extern int _11ApeProfiler$s_mode;
extern unsigned char _11ApeProfiler$s_profiling;
extern unsigned char _11ApeProfiler$s_PrintLog;
extern float _11ApeProfiler$s_autologPerc;
extern ApeProfilerTick _11ApeProfiler$s_startTime;
extern void BuildHierarchicalOutput__11ApeProfiler(void);
extern void BuildHistory__11ApeProfilerRC15ApeProfilerTick(const ApeProfilerTick *total);
extern void BuildAccumOutput__11ApeProfiler(void);
extern void DumpLog__11ApeProfiler(void);

static __inline__ void ClearTick(ApeProfilerTick *tick)
{
    tick->time = 0;
    tick->frame = 0;
}

/* The time comes from the cycle counter of the processor or from the platform. */
static __inline__ ApeProfilerTick *GetTick(ApeProfilerTick *tick)
{
    if (_11ApeProfiler$s_timingMode == 0) {
        tick->time = EeCycles();
    } else {
        tick->time = gplatformGlobals.time;
    }
    tick->frame = gplatformGlobals.frame;
    return tick;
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

static __inline__ void SetTickDifference(ApeProfilerTick *out, const ApeProfilerTick *start, const ApeProfilerTick *stop)
{
    if (_11ApeProfiler$s_timingMode == 0) {
        out->time = GetElapsed(start->time, stop->time);
    } else {
        out->time = stop->time - start->time;
    }
    out->frame = stop->frame - start->frame;
}

void StopProfiling__11ApeProfiler(void)
{
    ApeProfilerTick now;
    ApeProfilerTick total;

    ClearTick(&now);
    ClearTick(&total);
    SetTickDifference(&total, &_11ApeProfiler$s_startTime, GetTick(&now));
    _11ApeProfiler$s_profiling = 0;
    if (_11ApeProfiler$s_mode == 0) {
        unsigned int i;

        for (i = 0; i < _11ApeProfiler$s_curEvent; i++) {
            float fraction = (double)_11ApeProfiler$s_event[i].elapsed.time / (double)total.time;

            _11ApeProfiler$s_event[i].fraction = fraction;
            if (fraction * 100.0f > _11ApeProfiler$s_autologPerc) {
                _11ApeProfiler$s_PrintLog = 1;
            }
        }
        BuildHierarchicalOutput__11ApeProfiler();
        if (_11ApeProfiler$s_PrintLog) {
            DumpLog__11ApeProfiler();
        }
    } else {
        unsigned int i;

        for (i = _11ApeProfiler$s_curEvent - 1; i != 0xFFFFFFFF; i--) {
            if (_11ApeProfiler$s_event[i].parent != 0xFFFFFFFF) {
                _11ApeProfiler$s_event[_11ApeProfiler$s_event[i].parent].children.time += _11ApeProfiler$s_event[i].elapsed.time;
            }
        }
        BuildHistory__11ApeProfilerRC15ApeProfilerTick(&total);
        BuildAccumOutput__11ApeProfiler();
        if (_11ApeProfiler$s_PrintLog) {
            DumpLog__11ApeProfiler();
        }
    }
}
