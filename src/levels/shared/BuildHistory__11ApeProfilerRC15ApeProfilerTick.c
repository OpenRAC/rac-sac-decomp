/* BuildHistory__11ApeProfilerRC15ApeProfilerTick -- 916 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the history of the profiler anew from the events of the last frame: for each event the
 * share of its own time and of its whole time in the given total, summed over the events
 * with the same number, and how many there were. The retail code also clears each difference
 * of two times before it writes it.
 */

typedef struct ApeProfilerTick {
    unsigned long time;         /* 0x00 */
    unsigned int count;         /* 0x08 */
} ApeProfilerTick;

typedef struct ApeProfilerEvent {
    char name[0x40];            /* 0x00 */
    int id;                     /* 0x40 */
    ApeProfilerTick stop;       /* 0x48 */
    ApeProfilerTick elapsed;    /* 0x58 */
    ApeProfilerTick children;   /* 0x68 */
    char pad_78[4];             /* 0x78 */
    unsigned int depth;         /* 0x7C */
    int field_80;               /* 0x80 */
    float fraction;             /* 0x84 */
} ApeProfilerEvent;

typedef struct ApeProfilerHistory {
    char name[0x40];            /* 0x00 */
    int id;                     /* 0x40 */
    float exclusive;            /* 0x44 */
    float inclusive;            /* 0x48 */
    int calls;                  /* 0x4C */
} ApeProfilerHistory;

extern unsigned int _11ApeProfiler$s_curEvent;
extern unsigned int _11ApeProfiler$s_curHistory;
extern int _11ApeProfiler$s_timingMode;
extern ApeProfilerEvent _11ApeProfiler$s_event[];
extern ApeProfilerHistory _11ApeProfiler$s_history[];
extern unsigned long GetMax__8ApeTimer(void);
extern char *Strcpy__9ApeStringPcPCc(char *to, const char *from);

static __inline__ unsigned long GetDifference(unsigned long start, unsigned long stop)
{
    if (start < stop) {
        return stop - start;
    }
    return stop + (GetMax__8ApeTimer() - start);
}

static __inline__ void ConstructTick(ApeProfilerTick *self)
{
    self->time = 0;
    self->count = 0;
}

static __inline__ void Subtract(ApeProfilerTick *out, const ApeProfilerTick *start, const ApeProfilerTick *stop)
{
    if (_11ApeProfiler$s_timingMode == 0) {
        out->time = GetDifference(start->time, stop->time);
    } else {
        out->time = stop->time - start->time;
    }
    out->count = stop->count - start->count;
}

void BuildHistory__11ApeProfilerRC15ApeProfilerTick(const ApeProfilerTick *total)
{
    unsigned int i;

    _11ApeProfiler$s_curHistory = 0;
    for (i = 0; i < _11ApeProfiler$s_curEvent; i++) {
        ApeProfilerTick own;
        float exclusive;
        float inclusive;
        unsigned int j;

        ConstructTick(&own);
        Subtract(&own, &_11ApeProfiler$s_event[i].children, &_11ApeProfiler$s_event[i].elapsed);
        exclusive = (double)own.time / (double)total->time;
        inclusive = (double)_11ApeProfiler$s_event[i].elapsed.time / (double)total->time;
        for (j = 0; j < _11ApeProfiler$s_curHistory; j++) {
            if (_11ApeProfiler$s_history[j].id == _11ApeProfiler$s_event[i].id) {
                _11ApeProfiler$s_history[j].calls++;
                _11ApeProfiler$s_history[j].exclusive += exclusive;
                _11ApeProfiler$s_history[j].inclusive += inclusive;
                break;
            }
        }
        if (j >= _11ApeProfiler$s_curHistory) {
            Strcpy__9ApeStringPcPCc(_11ApeProfiler$s_history[_11ApeProfiler$s_curHistory].name, _11ApeProfiler$s_event[i].name);
            _11ApeProfiler$s_history[_11ApeProfiler$s_curHistory].id = _11ApeProfiler$s_event[i].id;
            _11ApeProfiler$s_history[_11ApeProfiler$s_curHistory].calls = 1;
            _11ApeProfiler$s_history[_11ApeProfiler$s_curHistory].exclusive = exclusive;
            _11ApeProfiler$s_history[_11ApeProfiler$s_curHistory].inclusive = inclusive;
            _11ApeProfiler$s_curHistory++;
        }
    }
}
