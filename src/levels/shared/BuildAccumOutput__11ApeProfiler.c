/* BuildAccumOutput__11ApeProfiler -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the lines of the profiler page with the accumulated times: for each entry of the
 * history the share of its own time and of the time with its children, both in percent, the
 * number of calls and the name.
 */

typedef struct ApeProfilerHistory {
    char name[0x44];            /* 0x00 */
    float exclusive;            /* 0x44 */
    float inclusive;            /* 0x48 */
    int calls;                  /* 0x4C */
} ApeProfilerHistory;

typedef struct ApeProfilerOutput {
    char text[0x100];           /* 0x000 */
    float value;                /* 0x100 */
    unsigned int depth;         /* 0x104 */
    float accum;                /* 0x108 */
    const void *entry;          /* 0x10C */
} ApeProfilerOutput;

extern unsigned int _11ApeProfiler$s_curHistory;
extern unsigned short _11ApeProfiler$s_numOutputLines;
extern ApeProfilerHistory _11ApeProfiler$s_history[];
extern ApeProfilerOutput _11ApeProfiler$s_shadowOutput[];
extern const char D_FE_00130070[];
extern const char D_FE_00130078[];
extern const char D_FE_00130080[];
extern int Snprintf__9ApeStringPciPCce(char *out, int size, const char *format, ...);

void BuildAccumOutput__11ApeProfiler(void)
{
    unsigned int i;

    _11ApeProfiler$s_numOutputLines = 0;
    for (i = 0; i < _11ApeProfiler$s_curHistory; i++) {
        char exclusive[16];
        char inclusive[16];
        char calls[16];

        Snprintf__9ApeStringPciPCce(exclusive, 16, D_FE_00130070, _11ApeProfiler$s_history[i].exclusive * 100.0f);
        Snprintf__9ApeStringPciPCce(inclusive, 16, D_FE_00130070, _11ApeProfiler$s_history[i].inclusive * 100.0f);
        Snprintf__9ApeStringPciPCce(calls, 16, D_FE_00130078, _11ApeProfiler$s_history[i].calls);
        Snprintf__9ApeStringPciPCce(_11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].text, 0x100, D_FE_00130080,
            exclusive, inclusive, calls, _11ApeProfiler$s_history[i].name);
        _11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].depth = 0;
        _11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].value = _11ApeProfiler$s_history[i].exclusive * 100.0f;
        _11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].entry = &_11ApeProfiler$s_history[i];
        _11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].accum = _11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines].value;
        _11ApeProfiler$s_numOutputLines++;
    }
}
