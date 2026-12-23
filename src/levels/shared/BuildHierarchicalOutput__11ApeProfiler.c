/* BuildHierarchicalOutput__11ApeProfiler -- 1524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formats one output line per recorded event, indented by its depth: share of
 * the frame, seconds, kilobytes and name. The last line holds the totals of
 * the events at the top level.
 */

typedef struct ApeProfilerTick {
    unsigned long long time;    /* 0x00 */
    unsigned int count;         /* 0x08 */
} ApeProfilerTick;

typedef struct ApeProfilerEvent {
    char name[0x40];            /* 0x00 */
    int id;                     /* 0x40 */
    ApeProfilerTick stop;       /* 0x48 */
    ApeProfilerTick elapsed;    /* 0x58 */
    ApeProfilerTick start;      /* 0x68 */
    char pad_78[4];             /* 0x78 */
    unsigned int depth;         /* 0x7C */
    int field_80;               /* 0x80 */
    float fraction;             /* 0x84 */
} ApeProfilerEvent;             /* 0x88 */

typedef struct ApeProfilerOutput {
    char text[0x100];           /* 0x000 */
    float value;                /* 0x100 */
    unsigned int depth;         /* 0x104 */
    float accum;                /* 0x108 */
    const ApeProfilerEvent *entry;  /* 0x10C */
} ApeProfilerOutput;            /* 0x110 */

typedef struct AglGlobals {
    char pad_00[0x14];
    float rate;                 /* 0x14 */
} AglGlobals;

extern unsigned int _11ApeProfiler$s_curEvent;
extern unsigned short _11ApeProfiler$s_numOutputLines;
extern int _11ApeProfiler$s_timingMode;
extern float _11ApeProfiler$s_autologPerc;
extern ApeProfilerEvent _11ApeProfiler$s_event[];
extern ApeProfilerOutput _11ApeProfiler$s_shadowOutput[];
extern unsigned long long _8ApeTimer$s_freq;
extern AglGlobals gaglGlobals;

extern int sprintf(char *out, const char *format, ...);
extern char *StrncpyTerm__9ApeStringPcPCci(char *to, const char *from, int size);

static __inline__ unsigned int GetMicroseconds(unsigned long long time)
{
    return time * 1000000 / _8ApeTimer$s_freq;
}

static __inline__ float Scale(float value, float factor)
{
    return value * factor;
}

static __inline__ float GetSeconds(const ApeProfilerTick *tick)
{
    if (_11ApeProfiler$s_timingMode == 0)
        return Scale(Scale(GetMicroseconds(tick->time), 0.001f), 0.001f);
    return tick->time / gaglGlobals.rate;
}

static __inline__ unsigned int GetKilobytes(const ApeProfilerTick *tick)
{
    return Scale(tick->count, 1.0f / 1024.0f);
}

void BuildHierarchicalOutput__11ApeProfiler(void)
{
    float totalSeconds;
    unsigned int totalKilobytes;

    _11ApeProfiler$s_numOutputLines = 0;
    totalKilobytes = 0;
    totalSeconds = 0.0f;
    {
        unsigned int i;

        for (i = 0; i < _11ApeProfiler$s_curEvent; i++) {
            _11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].depth = _11ApeProfiler$s_event[i].depth;
            _11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].value = _11ApeProfiler$s_event[i].fraction * 100.0f;
            _11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].entry = &_11ApeProfiler$s_event[i];
            _11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].accum = _11ApeProfiler$s_event[i].fraction * 100.0f;
            {
                char line[0x100];
                char name[0x100];
                char percent[16];
                char seconds[16];
                char kilobytes[16];
                unsigned short j;

                sprintf(percent, "%3.1f", _11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].accum);
                sprintf(seconds, "%3.3f", GetSeconds(&_11ApeProfiler$s_event[i].elapsed));
                sprintf(kilobytes, "%5d", GetKilobytes(&_11ApeProfiler$s_event[i].elapsed));
                sprintf(name, "+--%s", _11ApeProfiler$s_event[i].name);

                if (_11ApeProfiler$s_event[i].depth == 0) {
                    totalSeconds += GetSeconds(&_11ApeProfiler$s_event[i].elapsed);
                    totalKilobytes += GetKilobytes(&_11ApeProfiler$s_event[i].elapsed);
                }
                for (j = 0; j < _11ApeProfiler$s_event[i].depth; j++) {
                    sprintf(line, "   %s", name);
                    StrncpyTerm__9ApeStringPcPCci(name, line, 0x100);
                }

                if (_11ApeProfiler$s_event[i].fraction * 100.0f > _11ApeProfiler$s_autologPerc) {
                    sprintf(_11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].text,
                            "->%5s | %7s | %5s | %s\n", percent, seconds, kilobytes, name);
                } else {
                    sprintf(_11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].text,
                            "  %5s | %7s | %5s | %s\n", percent, seconds, kilobytes, name);
                }
                _11ApeProfiler$s_numOutputLines++;
            }
        }
    }

    {
        char seconds[16];
        char kilobytes[16];

        sprintf(seconds, "%3.3f", totalSeconds);
        sprintf(kilobytes, "%5d", totalKilobytes);
        sprintf(_11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].text,
                "    100 | %7s | %5s   TOTALS\n", seconds, kilobytes);
        _11ApeProfiler$s_numOutputLines++;
    }
}
